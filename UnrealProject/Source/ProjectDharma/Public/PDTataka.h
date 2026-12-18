#pragma once

#include "CoreMinimal.h"
#include "PDBossCharacter.h"
#include "PDEncounterTiming.h"
#include "PDTataka.generated.h"

class ULevelSequence;
class ULevelSequencePlayer;
class APDCharacter;

UCLASS()
class PROJECTDHARMA_API APDTataka : public APDBossCharacter
{
    GENERATED_BODY()
public:
    APDTataka();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    virtual FPDCombatHitInfo ApplyCombatDamage(float Damage, float InPoiseDamage, AActor* Source,
        const FVector& HitPoint, bool bIsRanged) override;
    UPROPERTY(EditAnywhere, Category="Forest") TObjectPtr<ULevelSequence> Introduction;
    UPROPERTY(EditAnywhere, Category="Forest") TObjectPtr<ULevelSequence> Farewell;
    UPROPERTY(EditAnywhere, Category="Forest") float EntryRadius = 1400.f;
    UFUNCTION(BlueprintImplementableEvent) void OnForestWarning(FName Action, FVector WarningPosition, float Radius, float Duration);
    UFUNCTION(BlueprintImplementableEvent) void OnForestWarningCleared(bool bResolved);
    FString WarningText() const;
    bool WarningFocus(FVector& Point, int32 Index) const;

protected:
    virtual bool TickEncounter(float DeltaSeconds) override;

private:
    DharmaForest::Cycle Cycle;
    FVector Focus = FVector::ZeroVector;
    FVector EchoPoint = FVector::ZeroVector;
    FVector Facing = FVector::ForwardVector;
    FTransform Origin;
    TWeakObjectPtr<APDCharacter> Challenger;
    UPROPERTY(Transient) TObjectPtr<ULevelSequencePlayer> Movie;
    UPROPERTY(Transient) TMap<FName, TObjectPtr<class USoundWave>> ForestSounds;
    UPROPERTY(Transient) TObjectPtr<class UAudioComponent> WarningAudio;
    void ClearWarning(bool bResolved);
    void PlayScene(ULevelSequence* Sequence);
    void ResetEncounter();
    void ReleaseCamera();
};
