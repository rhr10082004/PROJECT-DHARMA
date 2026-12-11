#pragma once

#include "CoreMinimal.h"
#include "PDCombatTypes.generated.h"

UENUM(BlueprintType)
enum class EPDCharacterIdentity : uint8
{
    Rama,
    Lakshmana,
    Hanuman,
    Sita
};

UENUM(BlueprintType)
enum class ERamaAppearanceStage : uint8
{
    Childhood,
    RoyalTraining,
    YoungPrince,
    ForestExile,
    ExperiencedWarrior,
    AllianceLeader,
    WarriorOfLanka,
    CrownedRuler
};

UENUM(BlueprintType)
enum class EPDWeaponClass : uint8
{
    Sword,
    DualBlades,
    Spear,
    HeavyWeapon,
    Gada,
    Bow,
    MythicWeapon
};

UENUM(BlueprintType)
enum class EPDArrowType : uint8
{
    Standard,
    Piercing,
    Agni,
    Varuna,
    Vayu,
    Celestial
};

UENUM(BlueprintType)
enum class EPDAttackType : uint8
{
    Light,
    Heavy,
    Charged,
    Running,
    DodgeCounter,
    ParryRiposte,
    Finisher,
    Astra
};

UENUM(BlueprintType)
enum class EPDDamageResult : uint8
{
    Hit,
    Blocked,
    Parried,
    Dodged,
    GuardBroken,
    Killed
};

USTRUCT(BlueprintType)
struct FPDCombatHitInfo
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly) float FinalDamage = 0.f;
    UPROPERTY(BlueprintReadOnly) float PoiseDamage = 0.f;
    UPROPERTY(BlueprintReadOnly) EPDDamageResult Result = EPDDamageResult::Hit;
    UPROPERTY(BlueprintReadOnly) bool bCriticalHit = false;
    UPROPERTY(BlueprintReadOnly) FVector ImpactPoint = FVector::ZeroVector;
};
