#pragma once
#include "CoreMinimal.h"
#include "PDAICharacter.h"
#include "PDBossCharacter.generated.h"

UCLASS()
class PROJECTDHARMA_API APDBossCharacter : public APDAICharacter
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 CurrentPhase = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float PhaseTwoHealthPercent = .65f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float PhaseThreeHealthPercent = .30f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float BossMaxHealth = 500.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bIntroPlayed = false;
    UFUNCTION(BlueprintCallable) void UpdateBossPhase();
    UFUNCTION(BlueprintImplementableEvent) void OnBossIntro();
    UFUNCTION(BlueprintImplementableEvent) void OnBossPhaseChanged(int32 NewPhase);
    UFUNCTION(BlueprintCallable) void BeginBossEncounter();
    virtual void ApplyEnemyDamage_Implementation(float Damage) override;
};
