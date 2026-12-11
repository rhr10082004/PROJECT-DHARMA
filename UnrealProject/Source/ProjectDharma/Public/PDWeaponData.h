#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDWeaponData.generated.h"

UENUM(BlueprintType)
enum class EPDWeaponClass : uint8
{
    Sword,
    DualBlades,
    Spear,
    HeavyWeapon,
    Bow,
    MythicWeapon
};

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDWeaponData : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName WeaponId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) EPDWeaponClass WeaponClass = EPDWeaponClass::Sword;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float BaseDamage = 20.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float Reach = 160.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float AttackSpeed = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float StaminaCostLight = 12.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float StaminaCostHeavy = 24.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float PoiseDamage = 18.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bSupportsAim = false;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bSupportsCharge = false;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float MaxChargeSeconds = 1.4f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TSubclassOf<class APDProjectile> ProjectileClass;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftObjectPtr<UAnimMontage> LightMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftObjectPtr<UAnimMontage> HeavyMontage;
};
