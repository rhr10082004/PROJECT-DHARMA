#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDBossData.generated.h"

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDBossData : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName BossId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float MaxHealth = 500.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float PhaseTwoHealthPercent = .65f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float PhaseThreeHealthPercent = .30f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> PhaseAttackPatterns;
};
