#pragma once

#include "CoreMinimal.h"
#include "PDAICharacter.h"
#include "PDBossData.h"
#include "PDBossCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDBossHealthChanged, FText, BossName, float, Health, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDBossPhaseEvent, int32, NewPhase);

UCLASS()
class PROJECTDHARMA_API APDBossCharacter : public APDAICharacter
{
    GENERATED_BODY()

public:
    APDBossCharacter();
    UPROPERTY(EditDefaultsOnly, Category="Boss") FName EncounterId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss") TObjectPtr<UPDBossData> BossData;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss") int32 CurrentPhase = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss") float PhaseTwoHealthPercent = 0.65f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss") float PhaseThreeHealthPercent = 0.30f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss") float BossMaxHealth = 500.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss") float ArenaRadius = 2400.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss") bool bIntroPlayed = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Boss") bool bEncounterActive = false;

    UFUNCTION(BlueprintCallable, Category = "Boss") void UpdateBossPhase();
    UFUNCTION(BlueprintCallable, Category = "Boss") void BeginBossEncounter();

    UFUNCTION(BlueprintImplementableEvent, Category = "Boss") void OnBossIntro();
    UFUNCTION(BlueprintImplementableEvent, Category = "Boss") void OnBossPhaseChanged(int32 NewPhase);
    UFUNCTION(BlueprintImplementableEvent, Category = "Boss") void OnBossConclusion();

    UPROPERTY(BlueprintAssignable, Category = "Boss") FPDBossHealthChanged OnBossHealthChanged;
    UPROPERTY(BlueprintAssignable, Category = "Boss") FPDBossPhaseEvent OnBossPhaseChangedDelegate;

    virtual FPDCombatHitInfo ApplyCombatDamage(float Damage, float InPoiseDamage, AActor* Source, const FVector& HitPoint, bool bIsRanged) override;
};
