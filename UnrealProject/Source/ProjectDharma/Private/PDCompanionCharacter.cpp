#include "PDCompanionCharacter.h"
#include "AIController.h"
#include "PDBossCharacter.h"
#include "PDAICharacter.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "Engine/World.h"

APDCompanionCharacter::APDCompanionCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void APDCompanionCharacter::SetCompanionStance(EPDCompanionStance NewStance)
{
    Stance = NewStance;
}

void APDCompanionCharacter::SpeakContextualLine(const FText& Line)
{
    OnCompanionLineSpoken(Line);
}

void APDCompanionCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!GetWorld() || Stance == EPDCompanionStance::HoldPosition) return;

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    AAIController* AI = Cast<AAIController>(GetController());
    if (!Player || !AI) return;

    const float DistToPlayer = FVector::Distance(GetActorLocation(), Player->GetActorLocation());
    // Step aside if too close to player so companions never block doorways or player movement
    if (DistToPlayer < PlayerClearanceRadius)
    {
        const FVector Away = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D() + Player->GetActorRightVector() * 0.5f;
        AI->MoveToLocation(GetActorLocation() + Away.GetSafeNormal2D() * 180.f, 20.f);
        return;
    }

    if (Stance == EPDCompanionStance::AssistCombat)
    {
        APDAICharacter* NearestEnemy = nullptr;
        float BestDist = 1400.f;
        for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
        {
            APDAICharacter* Enemy = *It;
            if (!IsValid(Enemy) || Enemy->EnemyHealth <= 0.f) continue;
            const auto* Boss = Cast<APDBossCharacter>(Enemy);
            if (Boss && !Boss->bEncounterActive) continue;
            const float EnemyDist = FVector::Distance(Player->GetActorLocation(), Enemy->GetActorLocation());
            if (EnemyDist < BestDist)
            {
                BestDist = EnemyDist;
                NearestEnemy = Enemy;
            }
        }

        if (NearestEnemy)
        {
            const float DistToEnemy = FVector::Distance(GetActorLocation(), NearestEnemy->GetActorLocation());
            if (DistToEnemy > 210.f)
            {
                AI->MoveToActor(NearestEnemy, 160.f);
            }
            else if (GetWorld()->GetTimeSeconds() >= NextAssistTime &&
                     AI->LineOfSightTo(NearestEnemy) && !NearestEnemy->bAttackTelegraphing)
            {
                AI->StopMovement();
                SetActorRotation((NearestEnemy->GetActorLocation()-GetActorLocation()).GetSafeNormal2D().Rotation());
                NextAssistTime = GetWorld()->GetTimeSeconds() + AssistCooldown;
                NearestEnemy->ApplyCombatDamage(AssistDamage, 12.f, this, NearestEnemy->GetActorLocation(), false);
            }
            return;
        }
    }

    if (DistToPlayer > FollowDistance)
    {
        const FVector FollowSpot = Player->GetActorLocation() - Player->GetActorForwardVector() * 180.f + Player->GetActorRightVector() * 120.f;
        AI->MoveToLocation(FollowSpot, 50.f);
    }
}
