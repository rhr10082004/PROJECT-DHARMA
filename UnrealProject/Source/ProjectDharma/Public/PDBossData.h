#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDBossData.generated.h"

USTRUCT(BlueprintType)
struct FPDBossPhaseConfig
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 PhaseNumber = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText PhaseTitle;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float HealthThresholdPercent = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float AttackDamageMultiplier = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float WindupSeconds = 0.72f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float VulnerabilityWindowSeconds = 1.5f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) bool bEnablesCelestialAttacks = false;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> PhaseAttackPatterns;
};

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDBossData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName BossId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Subtitle;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 ChapterNumber = 2;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float MaxHealth = 500.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float MaxPoise = 120.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float PhaseTwoHealthPercent = 0.65f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float PhaseThreeHealthPercent = 0.30f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> PhaseAttackPatterns;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FPDBossPhaseConfig> Phases;
};
