#include "Misc/AutomationTest.h"
#include "Engine/GameInstance.h"
#include "PDCampaignSubsystem.h"
#include "PDKnowledgeSubsystem.h"
#include "PDProgressionComponent.h"
#include "PDDharmaBalance.h"
#include "PDQuestSubsystem.h"
#include "PDInventoryComponent.h"
#include "PDSaveGame.h"
#include "PDCharacterRoster.h"
#include "Kismet/GameplayStatics.h"
#include "PDGroveRules.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPDCampaignChaptersTest, "ProjectDharma.Campaign.TenChaptersSeeded",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FPDCampaignChaptersTest::RunTest(const FString& Parameters)
{
    UPDCampaignSubsystem* Campaign = NewObject<UPDCampaignSubsystem>(NewObject<UGameInstance>());
    Campaign->SeedCanonicalCampaign();
    const TArray<FPDCampaignChapterSummary> Chapters = Campaign->GetAllChapters();

    if (!TestEqual(TEXT("Ten Ramayana chapters seeded"), Chapters.Num(), 10)) return false;
    TestTrue(TEXT("Chapter 1 unlocked by default"), Campaign->IsChapterUnlocked(1));
    TestFalse(TEXT("Chapter 2 locked initially"), Campaign->IsChapterUnlocked(2));
    TestEqual(TEXT("Chapter 7 playable lead is Hanuman"), Chapters[6].LeadCharacter, EPDCharacterIdentity::Hanuman);
    TestTrue(TEXT("Completing Chapter 1 unlocks Chapter 2"), Campaign->CompleteCurrentChapter());
    TestTrue(TEXT("Chapter 2 unlocked after Chapter 1"), Campaign->IsChapterUnlocked(2));
    for (int32 Chapter = 2; Chapter <= 10; ++Chapter)
    {
        TestEqual(TEXT("Advance in campaign order"), Campaign->CurrentChapterNumber, Chapter);
        TestTrue(TEXT("Chapter can be completed"), Campaign->CompleteCurrentChapter());
        TestTrue(TEXT("Completion recorded"), Campaign->GetChapterInfo(Chapter).bCompleted);
    }
    TestEqual(TEXT("Final chapter stays selected"), Campaign->CurrentChapterNumber, 10);
    Campaign->RestoreCampaignState(1, {}, {});
    TestEqual(TEXT("Fresh campaign locks later chapters"), Campaign->GetHighestUnlockedChapter(), 1);
    TestFalse(TEXT("Fresh campaign clears completion"), Campaign->GetChapterInfo(1).bCompleted);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPDProgressionAndInventoryTest, "ProjectDharma.Gameplay.ProgressionAndQuiver",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FPDProgressionAndInventoryTest::RunTest(const FString& Parameters)
{
    UPDProgressionComponent* Progression = NewObject<UPDProgressionComponent>();
    Progression->InitializeSkillTree(EPDCharacterIdentity::Rama);
    Progression->AddExperience(250);
    TestTrue(TEXT("Level increases with XP"), Progression->Level >= 2);
    TestTrue(TEXT("Steady Draw skill unlocks"), Progression->UnlockSkill(TEXT("steady_draw"), 1));
    TestTrue(TEXT("Bow mastery increases after Steady Draw"), Progression->BowMasteryMultiplier > 1.f);

    UPDInventoryComponent* Inventory = NewObject<UPDInventoryComponent>();
    Inventory->SeedDefaultQuiver();
    const int32 InitialArrows = Inventory->GetArrowCount(EPDArrowType::Standard);
    TestTrue(TEXT("Quiver has standard arrows"), InitialArrows > 0);
    TestTrue(TEXT("Consuming arrow succeeds"), Inventory->ConsumeArrow(EPDArrowType::Standard));
    TestEqual(TEXT("Arrow count decrements by 1"), Inventory->GetArrowCount(EPDArrowType::Standard), InitialArrows - 1);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPDQuestAndDharmaTest, "ProjectDharma.Narrative.QuestsAndKnowledge",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FPDQuestAndDharmaTest::RunTest(const FString& Parameters)
{
    UGameInstance* Instance = NewObject<UGameInstance>();
    UPDQuestSubsystem* Quests = NewObject<UPDQuestSubsystem>(Instance);
    UPDQuestData* Q1 = NewObject<UPDQuestData>();
    Q1->QuestId = TEXT("rama-birth");
    Q1->ObjectiveIds = { TEXT("explore"), TEXT("train") };

    TestTrue(TEXT("Begin valid quest"), Quests->BeginQuest(Q1));
    TestTrue(TEXT("Advance objective 1"), Quests->AdvanceObjective(TEXT("rama-birth")));
    TestEqual(TEXT("Active step advances once"), Quests->GetActiveObjective(TEXT("rama-birth")), 1);
    const auto TrainingSave = Quests->GetAllProgress();
    Quests->RestoreProgress({});
    TestEqual(TEXT("No step before initialization"), Quests->GetActiveObjective(TEXT("rama-birth")), INDEX_NONE);
    Quests->RestoreProgress(TrainingSave);
    TestEqual(TEXT("Restoring does not repeat an earlier lesson"), Quests->GetActiveObjective(TEXT("rama-birth")), 1);
    TestFalse(TEXT("Quest not yet completed"), Quests->HasCompletedQuest(TEXT("rama-birth")));
    TestTrue(TEXT("Advance objective 2"), Quests->AdvanceObjective(TEXT("rama-birth")));
    TestEqual(TEXT("Completed lessons have no active step"), Quests->GetActiveObjective(TEXT("rama-birth")), INDEX_NONE);
    TestTrue(TEXT("Quest completed"), Quests->HasCompletedQuest(TEXT("rama-birth")));

    Quests->RestoreProgress({});
    TestFalse(TEXT("Fresh campaign clears quests"), Quests->HasCompletedQuest(TEXT("rama-birth")));
    UPDKnowledgeSubsystem* Knowledge = NewObject<UPDKnowledgeSubsystem>(Instance);
    Knowledge->SeedLoreEntries();
    TestTrue(TEXT("Rama entry unlocked initially"), Knowledge->IsEntryUnlocked(TEXT("rama")));
    TestTrue(TEXT("Unlocking Hanuman entry returns true once"), Knowledge->UnlockEntry(TEXT("hanuman")));
    TestFalse(TEXT("Re-unlocking Hanuman returns false"), Knowledge->UnlockEntry(TEXT("hanuman")));

    const auto SavedEntries = Knowledge->GetUnlockedEntryIds();
    Knowledge->RestoreUnlockedEntries({});
    TestFalse(TEXT("Earlier save does not inherit Hanuman"), Knowledge->IsEntryUnlocked(TEXT("hanuman")));
    TestTrue(TEXT("Default lore survives reset"), Knowledge->IsEntryUnlocked(TEXT("rama")));
    Knowledge->RestoreUnlockedEntries(SavedEntries);
    TestTrue(TEXT("Later save restores Hanuman"), Knowledge->IsEntryUnlocked(TEXT("hanuman")));

    UPDDharmaBalance* Dharma = NewObject<UPDDharmaBalance>(Instance);
    Dharma->RecordDharmaAction(70.f, TEXT("Protected Vishwamitra yajna"));
    TestEqual(TEXT("Alignment becomes Guardian"), Dharma->GetAlignmentPath(), EPDAlignmentPath::Guardian);
    return true;
}


IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPDCharacterRosterTest, "ProjectDharma.Characters.StageSelection",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FPDCharacterRosterTest::RunTest(const FString& Parameters)
{
    auto* Roster = NewObject<UPDCharacterRoster>();
    Roster->Members.SetNum(2);
    Roster->Members[0].bAllStages = true;
    Roster->Members[1].Stage = ERamaAppearanceStage::ForestExile;
    TestTrue(TEXT("Exile costume overrides default"), Roster->FindAppearance(EPDCharacterIdentity::Rama,
        ERamaAppearanceStage::ForestExile) == &Roster->Members[1]);
    TestTrue(TEXT("Young prince falls back to Rama only"), Roster->FindAppearance(EPDCharacterIdentity::Rama,
        ERamaAppearanceStage::YoungPrince) == &Roster->Members[0]);
    TestNull(TEXT("Hanuman cannot inherit Rama's rig"), Roster->FindAppearance(EPDCharacterIdentity::Hanuman,
        ERamaAppearanceStage::AllianceLeader));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPDGroveSaveTest, "ProjectDharma.Forest.SaveAfterVictory",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FPDGroveSaveTest::RunTest(const FString& Parameters)
{
    auto* Quests = NewObject<UPDQuestSubsystem>(NewObject<UGameInstance>());
    auto* Quest = NewObject<UPDQuestData>();
    const FName Id(TEXT("the-silent-grove"));
    Quest->QuestId = Id;
    Quest->ObjectiveIds = {FName(TEXT("Grove.Tree")), FName(TEXT("Grove.Tataka")), FName(TEXT("Grove.Lakshmana"))};
    TestTrue(TEXT("Start investigation"), Quests->BeginQuest(Quest));
    TestTrue(TEXT("Inspect"), Quests->AdvanceObjective(Id));
    TestTrue(TEXT("Defeat"), Quests->AdvanceObjective(Id));
    auto* Save = NewObject<UPDSaveGame>();
    Save->QuestProgress = Quests->GetAllProgress();
    Save->DefeatedBosses.Add(TEXT("tataka"));
    Save->SavedQuiver.Add(EPDArrowType::Standard, 0);
    TArray<uint8> Bytes;
    if (!TestTrue(TEXT("Serialize checkpoint"), UGameplayStatics::SaveGameToMemory(Save, Bytes))) return false;
    auto* Restored = Cast<UPDSaveGame>(UGameplayStatics::LoadGameFromMemory(Bytes));
    if (!TestNotNull(TEXT("Read checkpoint"), Restored)) return false;
    Quests->RestoreProgress(Restored->QuestProgress);
    TestEqual(TEXT("Return to Lakshmana"), Quests->GetActiveObjective(Id), DharmaGrove::Return);
    TestTrue(TEXT("Boss remembered"), Restored->DefeatedBosses.Contains(TEXT("tataka")));
    const int32* Arrows = Restored->SavedQuiver.Find(EPDArrowType::Standard);
    TestTrue(TEXT("Empty quiver preserved"), Arrows && *Arrows == 0);
    TestTrue(TEXT("Speak"), Quests->AdvanceObjective(Id));
    TestFalse(TEXT("Cannot finish twice"), Quests->AdvanceObjective(Id));
    TestFalse(TEXT("Cannot restart"), Quests->BeginQuest(Quest));
    return true;
}
