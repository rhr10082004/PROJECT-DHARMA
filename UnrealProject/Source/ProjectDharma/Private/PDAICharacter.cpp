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
            APawn* PlayerPawn = Player;
            GetWorldTimerManager().SetTimerForNextTick([this, PlayerPawn]() {
                if (!PlayerPawn || !IsValid(this) || AIState != EPDAIState::Attack || !bAttackTelegraphing) return;
                if (GetWorld())
                {
                    GetWorldTimerManager().SetTimer(AttackTimerHandle, [this, PlayerPawn]() {
                        if (!IsValid(this) || AIState == EPDAIState::Death) return;
                        bAttackTelegraphing = false;
                        if (FVector::Distance(GetActorLocation(), PlayerPawn->GetActorLocation()) <= AttackRadius)
                        {
                            if (APDCharacter* PlayerCharacter = Cast<APDCharacter>(PlayerPawn))
                                PlayerCharacter->ApplyDamageFrom(this, AttackDamage);
                        }
                        OnEnemyAttackResolved();
                        NextAttackTime = GetWorld()->GetTimeSeconds() + 1.35f;
                    }, AttackWindup, false);
                }
            });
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
        if (State == EPDAIState::Attack)
            Controller->StopMovement();
    }
}

void APDAICharacter::ApplyEnemyDamage_Implementation(float Damage)
{
    EnemyHealth = FMath::Max(0.f, EnemyHealth - Damage);
    if (EnemyHealth <= 0.f)
        SetAIState(EPDAIState::Death);
    else
        SetAIState(EPDAIState::Stagger);
}
