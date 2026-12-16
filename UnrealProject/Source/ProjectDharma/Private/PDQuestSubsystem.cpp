#include "PDQuestSubsystem.h"

bool UPDQuestSubsystem::BeginQuest(UPDQuestData* Quest)
{
    if (!Quest || Quest->QuestId.IsNone() || Quest->ObjectiveIds.IsEmpty())
        return false;
    if (HasCompletedQuest(Quest->QuestId))
        return false;
    for (const FName Prerequisite : Quest->PrerequisiteQuestIds)
        if (!HasCompletedQuest(Prerequisite))
            return false;

    FPDQuestProgress& Progress = ProgressByQuest.FindOrAdd(Quest->QuestId);
    if (Progress.State == EPDQuestState::Active)
        return true;
    Progress.QuestId = Quest->QuestId;
    Progress.State = EPDQuestState::Active;
    Progress.ObjectiveCount = Quest->ObjectiveIds.Num();
    Progress.CurrentObjective = FMath::Clamp(Progress.CurrentObjective, 0, Progress.ObjectiveCount);
    OnQuestProgressChanged.Broadcast(Quest->QuestId, Progress.State);
    return true;
}

int32 UPDQuestSubsystem::GetActiveObjective(FName QuestId) const
{
    const auto* Entry = ProgressByQuest.Find(QuestId);
    return Entry && Entry->State == EPDQuestState::Active && Entry->CurrentObjective >= 0 &&
        Entry->CurrentObjective < Entry->ObjectiveCount ? Entry->CurrentObjective : INDEX_NONE;
}

bool UPDQuestSubsystem::AdvanceObjective(FName QuestId)
{
    FPDQuestProgress* Progress = ProgressByQuest.Find(QuestId);
    if (!Progress || Progress->State != EPDQuestState::Active)
        return false;
    Progress->CurrentObjective = FMath::Min(Progress->CurrentObjective + 1, Progress->ObjectiveCount);
    if (Progress->CurrentObjective >= Progress->ObjectiveCount)
        Progress->State = EPDQuestState::Completed;
    OnQuestProgressChanged.Broadcast(QuestId, Progress->State);
    return true;
}

bool UPDQuestSubsystem::HasCompletedQuest(FName QuestId) const
{
    const FPDQuestProgress* Progress = ProgressByQuest.Find(QuestId);
    return Progress && Progress->State == EPDQuestState::Completed;
}

TArray<FPDQuestProgress> UPDQuestSubsystem::GetAllProgress() const
{
    TArray<FPDQuestProgress> Result;
    ProgressByQuest.GenerateValueArray(Result);
    return Result;
}

void UPDQuestSubsystem::RestoreProgress(const TArray<FPDQuestProgress>& Progress)
{
    ProgressByQuest.Reset();
    for (const FPDQuestProgress& Entry : Progress)
        if (!Entry.QuestId.IsNone())
            ProgressByQuest.Add(Entry.QuestId, Entry);
}
