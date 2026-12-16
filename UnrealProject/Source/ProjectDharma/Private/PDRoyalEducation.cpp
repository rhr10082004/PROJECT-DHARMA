#include "PDGameMode.h"
#include "PDCharacter.h"
#include "PDProgressionComponent.h"
#include "PDQuestSubsystem.h"
#include "PDCampaignSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

namespace Ayodhya
{
    struct FScene
    {
        FName Tag;
        bool bTarget;
        const TCHAR* Prompt;
        const TCHAR* Dialogue;
    };

    static const FScene Scenes[] = {
        {TEXT("Ayodhya.Vashishtha"), false, TEXT("Join Vashishtha for the morning lesson"),
            TEXT("Vashishtha: A ruler must hear the quietest voice in the court. Who has yet to speak?")},
        {TEXT("Ayodhya.Lakshmana"), false, TEXT("Meet Lakshmana in the training court"),
            TEXT("Lakshmana: You promised me one last trial, brother. Can you still ring the lotus bell?")},
        {TEXT("Ayodhya.Lotus"), true, TEXT("Ring the lotus bell in the royal archery trial"),
            TEXT("Lakshmana: Listen! Another bell from the palace. Father has summoned us.")},
        {TEXT("Ayodhya.Vishwamitra"), false, TEXT("Hear Vishwamitra in the royal assembly"),
            TEXT("Vishwamitra: Rama, our sacred rites are under threat. Will you come with me to the forest?")},
        {TEXT("Ayodhya.Kausalya"), false, TEXT("Take leave of Kausalya"),
            TEXT("Kausalya: Each evening I will light a lamp here. Wherever you rest, know I am thinking of you.")},
        {TEXT("Ayodhya.ForestGate"), false, TEXT("Meet your brother at the forest gate"),
            TEXT("Lakshmana: I packed two bedrolls. You did not think I would let you go alone?")}
    };
    static const FName QuestId(TEXT("rama-birth"));
}

void APDGameMode::BeginRoyalEducation()
{
    auto* Quests = GetGameInstance()->GetSubsystem<UPDQuestSubsystem>();
    if (!Quests) return;
    auto* Quest = NewObject<UPDQuestData>(this);
    Quest->QuestId = Ayodhya::QuestId;
    for (const auto& Scene : Ayodhya::Scenes) Quest->ObjectiveIds.Add(Scene.Tag);
    Quests->BeginQuest(Quest);
    bRoyalEducation = true;
}

int32 APDGameMode::GetRoyalStep() const
{
    if (!bRoyalEducation || CurrentChapter != 1) return INDEX_NONE;
    const auto* Quests = GetGameInstance()->GetSubsystem<UPDQuestSubsystem>();
    return Quests ? Quests->GetActiveObjective(Ayodhya::QuestId) : INDEX_NONE;
}

FString APDGameMode::GetRoyalCaption() const
{
    if (GetWorld()->GetTimeSeconds() < DialogueUntil) return DialogueLine;
    const int32 Step = GetRoyalStep();
    if (Step < 0 || Step >= static_cast<int32>(UE_ARRAY_COUNT(Ayodhya::Scenes))) return FString();
    const auto& Scene = Ayodhya::Scenes[Step];
    return FString(Scene.bTarget ? TEXT("") : TEXT("[E]  ")) + Scene.Prompt;
}

bool APDGameMode::TryRoyalScene(APDCharacter* Player, AActor* HitActor)
{
    const int32 Step = GetRoyalStep();
    if (!IsValid(Player) || Step < 0 || Step >= static_cast<int32>(UE_ARRAY_COUNT(Ayodhya::Scenes))) return false;
    const auto& Scene = Ayodhya::Scenes[Step];
    if (Scene.bTarget != (HitActor != nullptr)) return false;
    if (HitActor)
    {
        if (!HitActor->ActorHasTag(Scene.Tag)) return false;
    }
    else
    {
        TArray<AActor*> Candidates;
        UGameplayStatics::GetAllActorsWithTag(this, Scene.Tag, Candidates);
        if (!Candidates.ContainsByPredicate([Player](const AActor* Actor)
            { return IsValid(Actor) && Player->GetDistanceTo(Actor) <= 260.f; })) return false;
    }
    auto* Quests = GetGameInstance()->GetSubsystem<UPDQuestSubsystem>();
    if (!Quests || !Quests->AdvanceObjective(Ayodhya::QuestId)) return false;
    DialogueLine = Scene.Dialogue;
    DialogueUntil = GetWorld()->GetTimeSeconds() + 7.f;
    if (Player->ProgressionComponent)
    {
        Player->ProgressionComponent->AddExperience(Scene.bTarget ? 40 : 15);
        Player->Level = Player->ProgressionComponent->Level;
    }
    if (Quests->HasCompletedQuest(Ayodhya::QuestId))
    {
        if (auto* Campaign = GetGameInstance()->GetSubsystem<UPDCampaignSubsystem>())
        {
            Campaign->CompleteCurrentChapter();
        }
    }
    if (!AutoSaveCheckpoint(Scene.Tag.ToString()))
    {
        DialogueLine += TEXT("  [Checkpoint could not be saved]");
    }
    return true;
}
