#include "PDBossCharacter.h"

void APDBossCharacter::UpdateBossPhase()
{
    const int32 Previous = CurrentPhase;
    const float Percent = EnemyHealth / FMath::Max(1.f, BossMaxHealth);
    if (Percent <= PhaseThreeHealthPercent) CurrentPhase = 3;
    else if (Percent <= PhaseTwoHealthPercent) CurrentPhase = 2;
    else CurrentPhase = 1;
    if (Previous != CurrentPhase)
    {
        AttackWindup = CurrentPhase == 1 ? .75f : CurrentPhase == 2 ? .58f : .42f;
        AttackDamage = CurrentPhase == 1 ? 24.f : CurrentPhase == 2 ? 31.f : 39.f;
        OnBossPhaseChanged(CurrentPhase);
    }
}

void APDBossCharacter::BeginBossEncounter()
{
    if (bIntroPlayed)
        return;
    bIntroPlayed = true;
    EnemyHealth = BossMaxHealth;
    OnBossIntro();
}

void APDBossCharacter::ApplyEnemyDamage_Implementation(float Damage)
{
    Super::ApplyEnemyDamage_Implementation(Damage);
    UpdateBossPhase();
}
