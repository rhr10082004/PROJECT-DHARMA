#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PDGameMode.generated.h"

UCLASS()
class PROJECTDHARMA_API APDGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    APDGameMode();
    TWeakObjectPtr<class APDTataka> ForestBoss;
    bool TryForestInteraction(class APDCharacter* Hero);
    bool TryRoyalScene(class APDCharacter* Player, AActor* HitActor = nullptr);
    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "Campaign") void StartNewGame();
    UFUNCTION(BlueprintCallable, Category = "Campaign") bool ContinueLatestGame();
    UFUNCTION(BlueprintCallable, Category = "Save") bool SavePlayerProgress(const FString& SlotName);
    UFUNCTION(BlueprintCallable, Category = "Save") bool LoadPlayerProgress(const FString& SlotName);
    UFUNCTION(BlueprintCallable, Category = "Save") bool AutoSaveCheckpoint(const FString& CheckpointId);
    UFUNCTION(BlueprintCallable, Category = "Campaign") void AdvanceChapter();
    UFUNCTION(BlueprintCallable, Category = "Campaign") bool LaunchChapter(int32 ChapterNumber);
    UFUNCTION(BlueprintCallable, Category = "Campaign") void RecordBossDefeated(const FString& BossId);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Campaign") int32 CurrentChapter = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save") FString AutoSaveSlotName = TEXT("RamayanaAutoSave");
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Campaign") TArray<FString> DefeatedBosses;

private:
    friend class APDRouteHUD;
    void BeginForest();
    void UpdateForest();
    void ReconcileGroveVictory();
    void TrackForestObjective(const class APDCharacter* Hero);
    bool bForestActive = false;
    FString ForestObjective;
    TWeakObjectPtr<AActor> GroveTree;
    TWeakObjectPtr<AActor> GroveCompanion;
    TWeakObjectPtr<AActor> GroveOpponent;
    TWeakObjectPtr<AActor> GroveGoal;
    FTimerHandle ForestTimer;
    UPROPERTY(Transient) TObjectPtr<class UAudioComponent> CanopyAudio;
    UPROPERTY(Transient) TObjectPtr<class UAudioComponent> RiverAudio;
    double GroveVictoryTime = -1.;
    double ForestStartTime = 0.;
    FString ForestCaption;
    void BeginRoyalEducation();
    int32 GetRoyalStep() const;
    FString GetRoyalCaption() const;
    bool bRoyalEducation = false;
    FString DialogueLine;
    double DialogueUntil = 0.0;
    bool bWalkthrough = false;
    FString RouteTitle;
    void CheckRoute();
    FTimerHandle RouteTimer;
    TArray<TWeakObjectPtr<AActor>> RouteStops;
    int32 RouteIndex = 0;
    FString NextRouteMap;
    bool WriteProgress(const FString& SlotName, const FString& CheckpointId);
    void ApplyProgress(const class UPDSaveGame* Save, bool bNewGame);
    void ApplyChapter(const class UPDCampaignSubsystem* Campaign);
};
