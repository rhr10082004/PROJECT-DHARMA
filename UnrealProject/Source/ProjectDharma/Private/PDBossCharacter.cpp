#include "PDBossCharacter.h"
#include "PDGameMode.h"
#include "Kismet/GameplayStatics.h"

APDBossCharacter::APDBossCharacter()
{
    Archetype = EPDEnemyArchetype::EliteCommander;
    MaxPoise = 120.f;
    CurrentPoise = 120.f;
    ExperienceReward = 250;
}

void APDBossCharacter::BeginBossEncounter()
{
    if (BossData)
    {
        EnemyDisplayName = BossData->DisplayName;
        BossMaxHealth = FMath::Max(100.f, BossData->MaxHealth);
        MaxPoise = FMath::Max(40.f, BossData->MaxPoise);
        PhaseTwoHealthPercent = BossData->PhaseTwoHealthPercent;
        PhaseThreeHealthPercent = BossData->PhaseThreeHealthPercent;
    }

    if (bIntroPlayed) return;
    bIntroPlayed = true;
    bEncounterActive = true;
    EnemyMaxHealth = BossMaxHealth;
    EnemyHealth = BossMaxHealth;
    CurrentPoise = MaxPoise;
    OnBossIntro();
    OnBossHealthChanged.Broadcast(EnemyDisplayName, EnemyHealth, BossMaxHealth);
}

void APDBossCharacter::UpdateBossPhase()
{
    const int32 Previous = CurrentPhase;
    const float Percent = EnemyHealth / FMath::Max(1.f, BossMaxHealth);

    if (BossData && !BossData->Phases.IsEmpty())
    {
        int32 SelectedPhase = 1;
        for (const FPDBossPhaseConfig& Config : BossData->Phases)
        {
            if (Percent <= Config.HealthThresholdPercent)
            {
                SelectedPhase = FMath::Max(SelectedPhase, Config.PhaseNumber);
            }
        }
        CurrentPhase = SelectedPhase;
    }
    else
    {
        if (Percent <= PhaseThreeHealthPercent) CurrentPhase = 3;
        else if (Percent <= PhaseTwoHealthPercent) CurrentPhase = 2;
        else CurrentPhase = 1;
    }

    if (Previous != CurrentPhase)
    {
        AttackWindup = CurrentPhase == 1 ? 0.72f : CurrentPhase == 2 ? 0.56f : 0.42f;
        AttackDamage = CurrentPhase == 1 ? 24.f : CurrentPhase == 2 ? 32.f : 40.f;
        CurrentPoise = MaxPoise;
        OnBossPhaseChanged(CurrentPhase);
        OnBossPhaseChangedDelegate.Broadcast(CurrentPhase);
    }
}

FPDCombatHitInfo APDBossCharacter::ApplyCombatDamage(float Damage, float InPoiseDamage, AActor* Source, const FVector& HitPoint, bool bIsRanged)
{
    if (AIState == EPDAIState::Death) return {};
    if (!bIntroPlayed)
    {
        BeginBossEncounter();
    }

    const FPDCombatHitInfo Result = Super::ApplyCombatDamage(Damage, InPoiseDamage, Source, HitPoint, bIsRanged);
    OnBossHealthChanged.Broadcast(EnemyDisplayName, EnemyHealth, BossMaxHealth);

    if (EnemyHealth <= 0.f)
    {
        bEncounterActive = false;
        OnBossConclusion();
        if (APDGameMode* GameMode = Cast<APDGameMode>(UGameplayStatics::GetGameMode(this)))
        {
            const FString BossId = BossData && !BossData->BossId.IsNone()
                ? BossData->BossId.ToString()
                : EnemyDisplayName.ToString();
            GameMode->RecordBossDefeated(EncounterId.IsNone() ? BossId : EncounterId.ToString());
        }
    }
    else
    {
        UpdateBossPhase();
    }

    return Result;
}
