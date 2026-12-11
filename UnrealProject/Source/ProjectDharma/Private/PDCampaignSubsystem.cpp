#include "PDCampaignSubsystem.h"

void UPDCampaignSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    SeedCanonicalCampaign();
}

void UPDCampaignSubsystem::SeedCanonicalCampaign()
{
    if (!Chapters.IsEmpty()) return;

    auto AddChapter = [this](int32 Num, EPDChapter EnumVal, const TCHAR* Title, const TCHAR* Region,
        const TCHAR* Objective, const TCHAR* Synopsis, EPDCharacterIdentity Lead, ERamaAppearanceStage Stage,
        const TCHAR* QuestId, const TArray<FName>& Bosses, const TCHAR* MusicId, const TCHAR* MapPath, bool bUnlocked)
    {
        FPDCampaignChapterSummary Info;
        Info.ChapterNumber = Num;
        Info.ChapterEnum = EnumVal;
        Info.Title = FText::FromString(Title);
        Info.Region = FText::FromString(Region);
        Info.PrimaryObjective = FText::FromString(Objective);
        Info.Synopsis = FText::FromString(Synopsis);
        Info.LeadCharacter = Lead;
        Info.RamaStage = Stage;
        Info.StartingQuestId = FName(QuestId);
        Info.RequiredBosses = Bosses;
        Info.MusicThemeId = FName(MusicId);
        Info.TargetMapPath = MapPath;
        Info.bUnlocked = bUnlocked;
        Chapters.Add(Info);
    };

    AddChapter(1, EPDChapter::BirthOfRama, TEXT("Chapter 1 — The Birth of Rama"), TEXT("Ayodhya"),
        TEXT("Explore Ayodhya, complete royal education, and train in archery and swordplay."),
        TEXT("King Dasharatha welcomes Rama, Bharata, Lakshmana, and Shatrughna. The princes grow up learning Dharma and martial craft until Vishwamitra arrives."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::RoyalTraining, TEXT("rama-birth"), {},
        TEXT("Ayodhya"), TEXT("/Game/Dharma/Maps/L_Ayodhya"), true);

    AddChapter(2, EPDChapter::WarriorsJourney, TEXT("Chapter 2 — The Warrior's Journey"), TEXT("Sacred Forests & Siddhashrama"),
        TEXT("Escort Sage Vishwamitra, protect the sacred yajna, receive celestial astras, and witness Ahalya's liberation."),
        TEXT("Rama and Lakshmana venture into the wilderness to confront Tataka, Maricha, and Subahu."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::YoungPrince, TEXT("warriors-journey"),
        { FName("tataka"), FName("maricha_forest"), FName("subahu") },
        TEXT("Forest"), TEXT("/Game/Dharma/Maps/L_DandakaForest"), false);

    AddChapter(3, EPDChapter::Swayamvara, TEXT("Chapter 3 — The Swayamvara"), TEXT("Mithila"),
        TEXT("Meet King Janaka and Sita in Mithila and witness the ceremonial bow of Shiva."),
        TEXT("Rama lifts and strings the Pinaka bow in Janaka's assembly, uniting Rama and Sita in marriage."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::YoungPrince, TEXT("swayamvara"), {},
        TEXT("Sita"), TEXT("/Game/Dharma/Maps/L_Mithila"), false);

    AddChapter(4, EPDChapter::FourteenYearExile, TEXT("Chapter 4 — The Fourteen-Year Exile"), TEXT("Ayodhya to Panchavati"),
        TEXT("Accept the fourteen-year exile, honor Bharata's devotion, and defend Panchavati."),
        TEXT("Kaikeyi invokes her boons. Rama, Sita, and Lakshmana walk the forest path through Dandaka to Panchavati."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::ForestExile, TEXT("fourteen-year-exile"),
        { FName("khara"), FName("dushana") },
        TEXT("Exploration"), TEXT("/Game/Dharma/Maps/L_Panchavati"), false);

    AddChapter(5, EPDChapter::AbductionOfSita, TEXT("Chapter 5 — The Abduction of Sita"), TEXT("Panchavati & Southern Wilderness"),
        TEXT("Track the golden deer deception, honor Jatayu, and follow the trail through Kabandha and Shabari."),
        TEXT("Ravana abducts Sita while Maricha decoys Rama. Jatayu gives his life resisting Ravana and reveals the southern trail."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::ExperiencedWarrior, TEXT("abduction-of-sita"),
        { FName("kabandha") },
        TEXT("Emotional"), TEXT("/Game/Dharma/Maps/L_SouthernWilderness"), false);

    AddChapter(6, EPDChapter::AllianceOfKishkindha, TEXT("Chapter 6 — The Alliance of Kishkindha"), TEXT("Kishkindha"),
        TEXT("Meet Hanuman and Sugriva, resolve the conflict with Vali, and organize the search parties."),
        TEXT("Beneath Rishyamuka, Rama forms an enduring bond with Hanuman and Sugriva to locate Sita."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::AllianceLeader, TEXT("alliance-of-kishkindha"),
        { FName("vali") },
        TEXT("Rama"), TEXT("/Game/Dharma/Maps/L_Kishkindha"), false);

    AddChapter(7, EPDChapter::SearchForSita, TEXT("Chapter 7 — The Search for Sita"), TEXT("Southern Coast & Lanka"),
        TEXT("Play as Hanuman: leap across the ocean, overcome Surasa and Simhika, find Sita in Ashoka Vatika, and return."),
        TEXT("Reminded of his innate power by Jambavan, Hanuman crosses the ocean and brings Rama's signet ring to Sita."),
        EPDCharacterIdentity::Hanuman, ERamaAppearanceStage::AllianceLeader, TEXT("search-for-sita"),
        { FName("simhika"), FName("akshayakumara") },
        TEXT("Hanuman"), TEXT("/Game/Dharma/Maps/L_LankaInfiltration"), false);

    AddChapter(8, EPDChapter::BridgeToLanka, TEXT("Chapter 8 — The Bridge to Lanka"), TEXT("Southern Coast & Rama Setu"),
        TEXT("Welcome Vibhishana, seek the ocean deity's passage, and support Nala in constructing Rama Setu."),
        TEXT("The Vanara army gathers on the southern shore, welcomes Ravana's brother Vibhishana, and bridges the ocean."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::AllianceLeader, TEXT("bridge-to-lanka"), {},
        TEXT("Exploration"), TEXT("/Game/Dharma/Maps/L_CoastRamaSetu"), false);

    AddChapter(9, EPDChapter::GreatWarOfLanka, TEXT("Chapter 9 — The Great War of Lanka"), TEXT("Lanka & Himalayas"),
        TEXT("Command the siege of Lanka, retrieve the Sanjeevani herb as Hanuman, defeat Indrajit as Lakshmana, and vanquish Ravana."),
        TEXT("Across Lanka's fortifications, Kumbhakarna, Indrajit, and ten-headed Ravana fall before Dharma and Agastya's Aditya Hridayam."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::WarriorOfLanka, TEXT("great-war-of-lanka"),
        { FName("kumbhakarna"), FName("indrajit"), FName("ravana") },
        TEXT("Ravana"), TEXT("/Game/Dharma/Maps/L_LankaWar"), false);

    AddChapter(10, EPDChapter::ReturnOfRama, TEXT("Chapter 10 — The Return of Rama"), TEXT("Ayodhya & Valmiki's Hermitage"),
        TEXT("Return to Ayodhya aboard Pushpaka Vimana, witness Rama Rajya, and experience the Uttara Kanda epilogue."),
        TEXT("Bharata welcomes Rama home to a radiant Ayodhya, followed by Valmiki's hermitage, Lava and Kusha, and Rama's divine departure."),
        EPDCharacterIdentity::Rama, ERamaAppearanceStage::CrownedRuler, TEXT("return-of-rama"), {},
        TEXT("Ending"), TEXT("/Game/Dharma/Maps/L_AyodhyaReturn"), false);
}

bool UPDCampaignSubsystem::SelectChapter(int32 ChapterNumber)
{
    if (!IsChapterUnlocked(ChapterNumber)) return false;
    CurrentChapterNumber = FMath::Clamp(ChapterNumber, 1, 10);
    OnChapterChanged.Broadcast(CurrentChapterNumber);
    return true;
}

bool UPDCampaignSubsystem::CompleteCurrentChapter()
{
    const int32 Index = CurrentChapterNumber - 1;
    if (!Chapters.IsValidIndex(Index)) return false;
    Chapters[Index].bCompleted = true;

    if (Chapters.IsValidIndex(Index + 1))
    {
        Chapters[Index + 1].bUnlocked = true;
        CurrentChapterNumber = Chapters[Index + 1].ChapterNumber;
        OnChapterChanged.Broadcast(CurrentChapterNumber);
    }
    return true;
}

bool UPDCampaignSubsystem::IsChapterUnlocked(int32 ChapterNumber) const
{
    const int32 Index = ChapterNumber - 1;
    return Chapters.IsValidIndex(Index) && Chapters[Index].bUnlocked;
}

FPDCampaignChapterSummary UPDCampaignSubsystem::GetChapterInfo(int32 ChapterNumber) const
{
    const int32 Index = ChapterNumber - 1;
    return Chapters.IsValidIndex(Index) ? Chapters[Index] : FPDCampaignChapterSummary();
}

int32 UPDCampaignSubsystem::GetHighestUnlockedChapter() const
{
    int32 Highest = 1;
    for (const FPDCampaignChapterSummary& Entry : Chapters)
    {
        if (Entry.bUnlocked) Highest = FMath::Max(Highest, Entry.ChapterNumber);
    }
    return Highest;
}

void UPDCampaignSubsystem::RestoreCampaignState(int32 InCurrentChapter, const TArray<int32>& UnlockedList, const TArray<int32>& CompletedList)
{
    SeedCanonicalCampaign();
    for (FPDCampaignChapterSummary& Entry : Chapters)
    {
        Entry.bUnlocked = Entry.ChapterNumber == 1 || UnlockedList.Contains(Entry.ChapterNumber) || Entry.ChapterNumber <= InCurrentChapter;
        Entry.bCompleted = CompletedList.Contains(Entry.ChapterNumber);
    }
    CurrentChapterNumber = FMath::Clamp(InCurrentChapter, 1, 10);
    OnChapterChanged.Broadcast(CurrentChapterNumber);
}
