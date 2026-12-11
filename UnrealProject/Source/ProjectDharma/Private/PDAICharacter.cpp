#include "PDAICharacter.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "PDCharacter.h"
#include "TimerManager.h"
#include "GameFramework/CharacterMovementComponent.h"

APDAICharacter::APDAICharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void APDAICharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (AIState == EPDAIState::Death) return;
    if (AIState == EPDAIState::Stagger && GetWorld()->GetTimeSeconds() < StaggerRecoveryTime) return;
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player) return;
    const float Distance = FVector::Distance(GetActorLocation(), Player->GetActorLocation());
    if (Distance <= AttackRadius)
    {
        SetAIState(EPDAIState::Attack);
        if (!bAttackTelegraphing && GetWorld() && GetWorld()->GetTimeSeconds() >= NextAttackTime)
        {
            bAttackTelegraphing = true;
            OnEnemyAttackTelegraph();
            TWeakObjectPtr<APawn> Target(Player);
            FTimerDelegate ResolveAttack = FTimerDelegate::CreateWeakLambda(this, [this, Target]()
            {
                bAttackTelegraphing = false;
                if (AIState != EPDAIState::Attack || !Target.IsValid()) return;
                if (FVector::Distance(GetActorLocation(), Target->GetActorLocation()) <= AttackRadius &&
                    Controller && Controller->LineOfSightTo(Target.Get()))
                {
                    if (APDCharacter* PlayerCharacter = Cast<APDCharacter>(Target.Get()))
                        PlayerCharacter->ApplyDamageFrom(this, AttackDamage);
                }
                NextAttackTime = GetWorld()->GetTimeSeconds() + 1.35f;
                OnEnemyAttackResolved();
            });
            GetWorldTimerManager().SetTimer(AttackTimerHandle, ResolveAttack, FMath::Max(.05f, AttackWindup), false);
        }
    }
    else if (Distance <= DetectionRadius)
        SetAIState(EPDAIState::Pursuit);
    else if (AIState != EPDAIState::Patrol)
        SetAIState(EPDAIState::Idle);
}

void APDAICharacter::SetAIState(EPDAIState State)
{
    if (AIState == EPDAIState::Death) return;
    if (AIState == State) return;
    AIState = State;
    if (State != EPDAIState::Attack)
    {
        GetWorldTimerManager().ClearTimer(AttackTimerHandle);
        bAttackTelegraphing = false;
    }
    if (State == EPDAIState::Stagger)
    {
        StaggerRecoveryTime = GetWorld() ? GetWorld()->GetTimeSeconds() + .6f : 0.f;
        GetWorldTimerManager().ClearTimer(AttackTimerHandle);
        bAttackTelegraphing = false;
    }
    if (State == EPDAIState::Death)
    {
        GetWorldTimerManager().ClearTimer(AttackTimerHandle);
        bAttackTelegraphing = false;
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
    }
    if (AAIController* Controller = Cast<AAIController>(GetController()))
    {
        if (State == EPDAIState::Pursuit)
            Controller->MoveToActor(UGameplayStatics::GetPlayerPawn(this, 0), 140.f);
        if (State != EPDAIState::Pursuit && State != EPDAIState::Patrol)
            Controller->StopMovement();
    }
}

void APDAICharacter::ApplyEnemyDamage_Implementation(float Damage)
{
    if (AIState == EPDAIState::Death || !FMath::IsFinite(Damage) || Damage <= 0.f) return;
    EnemyHealth = FMath::Max(0.f, EnemyHealth - Damage);
    if (EnemyHealth <= 0.f)
        SetAIState(EPDAIState::Death);
    else
        SetAIState(EPDAIState::Stagger);
}
