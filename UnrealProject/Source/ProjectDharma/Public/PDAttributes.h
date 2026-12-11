#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDAttributes.generated.h"

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDAttributes : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="99")) int32 Strength = 10;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="99")) int32 Dexterity = 10;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="99")) int32 Endurance = 10;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="99")) int32 Vitality = 10;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="99")) int32 Spirit = 10;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="99")) int32 Resolve = 10;

    UFUNCTION(BlueprintPure) float GetMaxHealth() const;
    UFUNCTION(BlueprintPure) float GetMaxStamina() const;
};
