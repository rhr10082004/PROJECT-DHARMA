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
    bool WriteProgress(const FString& SlotName, const FString& CheckpointId);
    void ApplyProgress(const class UPDSaveGame* Save, bool bNewGame);
    void ApplyChapter(const class UPDCampaignSubsystem* Campaign);
};
