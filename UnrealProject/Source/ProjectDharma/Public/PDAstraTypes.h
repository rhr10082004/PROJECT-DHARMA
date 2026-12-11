#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDCombatTypes.h"
#include "PDAstraTypes.generated.h"

class APDProjectile;
class UNiagaraSystem;
class UAnimMontage;
class USoundBase;

UENUM(BlueprintType)
enum class EPDAstraElement : uint8
{
    Fire,      // Agneyastra
    Water,     // Varunastra
    Wind,      // Vayavyastra
    Serpent,   // Nagastra
    Avian,     // Garudastra
    Solar,     // Suryastra
    Supreme    // Brahmastra
};

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDAstraData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") FName AstraId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") FText MantraInvocation;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") FText LoreNote;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity") EPDAstraElement Element = EPDAstraElement::Fire;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Restrictions") TArray<EPDCharacterIdentity> AllowedCharacters;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Restrictions") int32 RequiredChapter = 2;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Restrictions") FName CountersAstraId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float DivineEnergyCost = 35.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float CooldownSeconds = 12.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float BaseDamage = 95.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float PoiseDamage = 65.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float AreaRadius = 350.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") float ProjectileSpeed = 3800.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") bool bRequiresBow = true;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat") TSubclassOf<APDProjectile> ProjectileClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Presentation") TSoftObjectPtr<UNiagaraSystem> InvocationEffect;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Presentation") TSoftObjectPtr<UAnimMontage> ActivationMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Presentation") TSoftObjectPtr<USoundBase> InvocationSound;
};
