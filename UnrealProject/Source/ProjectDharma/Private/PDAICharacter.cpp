#include "PDAICharacter.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PDCharacter.h"
#include "PDProjectile.h"
#include "PDProgressionComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

APDAICharacter::APDAICharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void APDAICharacter::BeginPlay()
{
    Super::BeginPlay();
    EnemyHealth = FMath::Max(1.f, EnemyMaxHealth);
    CurrentPoise = FMath::Max(1.f, MaxPoise);

    if (Archetype == EPDEnemyArchetype::ShieldGuard)
    {
        bCanBlockFrontalAttacks = true;
    }
    else if (Archetype == EPDEnemyArchetype::RakshasaArcher)
    {
        AttackRadius = FMath::Max(AttackRadius, 1250.f);
        PreferredCombatDistance = 850.f;
    }
}

bool APDAICharacter::HasLineOfSightToActor(const AActor* Target) const
{
    if (!Target || !GetWorld()) return false;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(EnemyLOS), true, this);
    const FVector Start = GetActorLocation() + FVector(0.f, 0.f, 60.f);
    const FVector End = Target->GetActorLocation() + FVector(0.f, 0.f, 60.f);
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        return true;
    }
    return Hit.GetActor() == Target;
}

void APDAICharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (AIState == EPDAIState::Death || !GetWorld()) return;

    if (TickEncounter(DeltaSeconds)) return;
    const float Now = GetWorld()->GetTimeSeconds();
    if (AIState == EPDAIState::Stagger)
    {
        if (Now < StaggerRecoveryTime) return;
        bExposedToFinisher = false;
        CurrentPoise = MaxPoise;
        SetAIState(EPDAIState::Idle);
    }

    if (CurrentPoise < MaxPoise && Now >= PoiseRegenAllowedAt)
    {
        CurrentPoise = FMath::Min(MaxPoise, CurrentPoise + 18.f * DeltaSeconds);
    }

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player)
    {
        AdvancePatrol();
        return;
    }

    const float Distance = FVector::Distance(GetActorLocation(), Player->GetActorLocation());
    const bool bHasLOS = Distance <= DetectionRadius && HasLineOfSightToActor(Player);

    if (Distance <= AttackRadius && bHasLOS)
    {
        if (bCanBlockFrontalAttacks && !bAttackTelegraphing && Now < NextAttackTime)
        {
            SetAIState(EPDAIState::Defence);
        }
        else
        {
            SetAIState(EPDAIState::Attack);
        }

        const FRotator LookRot = (Player->GetActorLocation() - GetActorLocation()).Rotation();
        SetActorRotation(FMath::RInterpTo(GetActorRotation(), FRotator(0.f, LookRot.Yaw, 0.f), DeltaSeconds, 8.f));

        if (!bAttackTelegraphing && Now >= NextAttackTime)
        {
            bAttackTelegraphing = true;
            SetAIState(EPDAIState::Attack);
            OnEnemyAttackTelegraph();

            TWeakObjectPtr<APawn> WeakPlayer(Player);
            GetWorldTimerManager().SetTimer(AttackTimerHandle, [this, WeakPlayer]() {
                if (!IsValid(this) || AIState == EPDAIState::Death || AIState == EPDAIState::Stagger) return;
                bAttackTelegraphing = false;
                if (WeakPlayer.IsValid())
                {
                    ExecuteMeleeOrRangedStrike(WeakPlayer.Get());
                }
                OnEnemyAttackResolved();
                if (GetWorld())
                {
                    NextAttackTime = GetWorld()->GetTimeSeconds() + AttackCooldown;
                }
            }, AttackWindup, false);
        }
    }
    else if (Distance <= DetectionRadius && bHasLOS)
    {
        SetAIState(EPDAIState::Pursuit);
    }
    else if (!PatrolWaypoints.IsEmpty())
    {
        SetAIState(EPDAIState::Patrol);
        AdvancePatrol();
    }
    else
    {
        SetAIState(EPDAIState::Idle);
    }
}

void APDAICharacter::ExecuteMeleeOrRangedStrike(APawn* TargetPawn)
{
    if (!TargetPawn || !HasLineOfSightToActor(TargetPawn)) return;

    if (Archetype == EPDEnemyArchetype::RakshasaArcher)
    {
        if (GetWorld())
        {
            TSubclassOf<APDProjectile> ProjectileType = RangedProjectileClass ? RangedProjectileClass : TSubclassOf<APDProjectile>(APDProjectile::StaticClass());
            const FVector SpawnLoc = GetActorLocation() + GetActorForwardVector() * 55.f + FVector(0.f, 0.f, 55.f);
            const FRotator AimRot = (TargetPawn->GetActorLocation() + FVector(0.f, 0.f, 45.f) - SpawnLoc).Rotation();
            FActorSpawnParameters Params;
            Params.Owner = this;
            Params.Instigator = this;
            Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
            if (APDProjectile* Arrow = GetWorld()->SpawnActor<APDProjectile>(ProjectileType, SpawnLoc, AimRot, Params))
            {
                Arrow->InitializeProjectile(this, AttackDamage, 2400.f, EPDArrowType::Standard, false);
            }
        }
        return;
    }

    if (FVector::Distance(GetActorLocation(), TargetPawn->GetActorLocation()) <= AttackRadius * 1.15f)
    {
        if (APDCharacter* PlayerCharacter = Cast<APDCharacter>(TargetPawn))
        {
            PlayerCharacter->ApplyDamageFrom(this, AttackDamage);
        }
    }
}

void APDAICharacter::AdvancePatrol()
{
    if (PatrolWaypoints.IsEmpty()) return;
    AAIController* AI = Cast<AAIController>(GetController());
    if (!AI) return;

    const FVector TargetPoint = PatrolWaypoints[CurrentPatrolIndex % PatrolWaypoints.Num()];
    if (FVector::DistSquared2D(GetActorLocation(), TargetPoint) < FMath::Square(120.f))
    {
        CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolWaypoints.Num();
    }
    AI->MoveToLocation(PatrolWaypoints[CurrentPatrolIndex % PatrolWaypoints.Num()], 60.f);
}

void APDAICharacter::SetAIState(EPDAIState State)
{
    if (AIState == EPDAIState::Death || AIState == State) return;
    AIState = State;

    if (State == EPDAIState::Stagger)
    {
        StaggerRecoveryTime = GetWorld() ? GetWorld()->GetTimeSeconds() + 0.85f : 0.f;
        GetWorldTimerManager().ClearTimer(AttackTimerHandle);
        bAttackTelegraphing = false;
    }
    else if (State == EPDAIState::Death)
    {
        GetWorldTimerManager().ClearTimer(AttackTimerHandle);
        bAttackTelegraphing = false;
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        OnEnemyDefeated();

        if (!bRewardsGranted)
        {
            bRewardsGranted = true;
            if (APDCharacter* PlayerChar = Cast<APDCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
            {
                if (PlayerChar->ProgressionComponent)
                {
                    PlayerChar->ProgressionComponent->AddExperience(ExperienceReward);
                }
                PlayerChar->UnbankedResolveCurrency += FMath::Max(5, ExperienceReward / 2);
            }
        }
    }

    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        if (State == EPDAIState::Pursuit)
        {
            AI->MoveToActor(UGameplayStatics::GetPlayerPawn(this, 0), PreferredCombatDistance);
        }
        else if (State == EPDAIState::Attack || State == EPDAIState::Defence || State == EPDAIState::Stagger || State == EPDAIState::Death)
        {
            AI->StopMovement();
        }
    }
}

void APDAICharacter::ApplyEnemyDamage_Implementation(float Damage)
{
    ApplyCombatDamage(Damage, Damage * 0.6f, nullptr, GetActorLocation(), false);
}

FPDCombatHitInfo APDAICharacter::ApplyCombatDamage(float Damage, float InPoiseDamage, AActor* Source, const FVector& HitPoint, bool bIsRanged)
{
    FPDCombatHitInfo Info;
    Info.ImpactPoint = HitPoint;
    if (AIState == EPDAIState::Death) return Info;

    float EffectiveDamage = FMath::Max(0.f, Damage);
    float EffectivePoise = FMath::Max(0.f, InPoiseDamage);

    if (AIState == EPDAIState::Defence && !bIsRanged && Source)
    {
        const FVector ToSource = (Source->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
        if (FVector::DotProduct(GetActorForwardVector(), ToSource) > 0.2f)
        {
            EffectiveDamage *= 0.25f;
            Info.Result = EPDDamageResult::Blocked;
        }
    }

    EnemyHealth = FMath::Max(0.f, EnemyHealth - EffectiveDamage);
    CurrentPoise = FMath::Max(0.f, CurrentPoise - EffectivePoise);
    PoiseRegenAllowedAt = GetWorld() ? GetWorld()->GetTimeSeconds() + 2.f : 0.f;

    Info.FinalDamage = EffectiveDamage;
    Info.PoiseDamage = EffectivePoise;

    if (EnemyHealth <= 0.f)
    {
        Info.Result = EPDDamageResult::Killed;
        SetAIState(EPDAIState::Death);
    }
    else if (CurrentPoise <= 0.f)
    {
        Info.Result = EPDDamageResult::GuardBroken;
        bExposedToFinisher = true;
        OnEnemyGuardBroken();
        SetAIState(EPDAIState::Stagger);
    }

    return Info;
}
