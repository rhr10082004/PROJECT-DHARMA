#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PDQuestTypes.h"
#include "PDQuestSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDQuestProgressChanged, FName, QuestId, EPDQuestState, State);

UCLASS()
class PROJECTDHARMA_API UPDQuestSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable) bool BeginQuest(UPDQuestData* Quest);
    UFUNCTION(BlueprintPure) int32 GetActiveObjective(FName QuestId) const;
    UFUNCTION(BlueprintCallable) bool AdvanceObjective(FName QuestId);
    UFUNCTION(BlueprintCallable) bool HasCompletedQuest(FName QuestId) const;
    UFUNCTION(BlueprintCallable) TArray<FPDQuestProgress> GetAllProgress() const;
    UFUNCTION(BlueprintCallable) void RestoreProgress(const TArray<FPDQuestProgress>& Progress);

    UPROPERTY(BlueprintAssignable) FPDQuestProgressChanged OnQuestProgressChanged;

private:
    UPROPERTY() TMap<FName, FPDQuestProgress> ProgressByQuest;
};
