#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDCombatTypes.h"
#include "PDWeaponData.generated.h"

class APDProjectile;
class UAnimMontage;
class USoundBase;
class UStaticMesh;

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDWeaponData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") FName WeaponId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") EPDWeaponClass WeaponClass = EPDWeaponClass::Sword;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") TArray<EPDCharacterIdentity> AllowedCharacters;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float BaseDamage = 20.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float Reach = 160.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float AttackSpeed = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float StaminaCostLight = 12.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float StaminaCostHeavy = 24.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float PoiseDamage = 18.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float StartupSeconds = 0.14f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float RecoverySeconds = 0.58f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ranged") bool bSupportsAim = false;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ranged") bool bSupportsCharge = false;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ranged") float MaxChargeSeconds = 1.4f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ranged") float ProjectileBaseSpeed = 3000.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ranged") TSubclassOf<APDProjectile> ProjectileClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression") int32 UpgradeLevel = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression") int32 MaxUpgradeLevel = 5;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression") float DamageBonusPerLevel = 6.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visuals") TSoftObjectPtr<UStaticMesh> WeaponMesh;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation") TArray<TSoftObjectPtr<UAnimMontage>> LightComboMontages;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation") TSoftObjectPtr<UAnimMontage> LightMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation") TSoftObjectPtr<UAnimMontage> HeavyMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation") TSoftObjectPtr<UAnimMontage> BowDrawMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation") TSoftObjectPtr<UAnimMontage> BowReleaseMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation") TSoftObjectPtr<UAnimMontage> NockArrowMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation") TSoftObjectPtr<UAnimMontage> FinisherMontage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio") TSoftObjectPtr<USoundBase> SwingOrDrawSound;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio") TSoftObjectPtr<USoundBase> ReleaseOrImpactSound;

    UFUNCTION(BlueprintPure, Category = "Weapon")
    float GetEffectiveDamage() const
    {
        return BaseDamage + FMath::Max(0, UpgradeLevel - 1) * DamageBonusPerLevel;
    }
};
