#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PDChapterTypes.h"
#include "PDCampaignSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDChapterChanged, int32, NewChapterNumber);

UCLASS()
class PROJECTDHARMA_API UPDCampaignSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UFUNCTION(BlueprintCallable, Category = "Campaign") void SeedCanonicalCampaign();
    UFUNCTION(BlueprintCallable, Category = "Campaign") bool SelectChapter(int32 ChapterNumber);
    UFUNCTION(BlueprintCallable, Category = "Campaign") bool CompleteCurrentChapter();
    UFUNCTION(BlueprintPure, Category = "Campaign") bool IsChapterUnlocked(int32 ChapterNumber) const;
    UFUNCTION(BlueprintPure, Category = "Campaign") FPDCampaignChapterSummary GetChapterInfo(int32 ChapterNumber) const;
    UFUNCTION(BlueprintPure, Category = "Campaign") TArray<FPDCampaignChapterSummary> GetAllChapters() const { return Chapters; }
    UFUNCTION(BlueprintPure, Category = "Campaign") int32 GetHighestUnlockedChapter() const;
    UFUNCTION(BlueprintCallable, Category = "Campaign") void RestoreCampaignState(int32 InCurrentChapter, const TArray<int32>& UnlockedList, const TArray<int32>& CompletedList);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Campaign") int32 CurrentChapterNumber = 1;
    UPROPERTY(BlueprintAssignable, Category = "Campaign") FPDChapterChanged OnChapterChanged;

    // Only held across level travel. Never persist an unconfirmed menu selection.
    UPROPERTY(Transient) TObjectPtr<class UPDSaveGame> PendingSave;
    int32 PendingChapter = 0;
    bool bStartFresh = false;
    bool bResumeCheckpoint = false;

private:
    UPROPERTY() TArray<FPDCampaignChapterSummary> Chapters;
};
