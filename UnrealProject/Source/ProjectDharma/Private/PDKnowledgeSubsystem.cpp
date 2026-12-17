#include "PDKnowledgeSubsystem.h"

void UPDKnowledgeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    SeedLoreEntries();
}

void UPDKnowledgeSubsystem::SeedLoreEntries()
{
    if (!Entries.IsEmpty()) return;

    auto AddEntry = [this](const TCHAR* Id, const TCHAR* Title, EPDKnowledgeCategory Cat,
        const TCHAR* Summary, const TCHAR* Tradition, bool bTraditional, bool bUnlocked)
    {
        FPDKnowledgeEntry Entry;
        Entry.EntryId = FName(Id);
        Entry.Title = FText::FromString(Title);
        Entry.Category = Cat;
        Entry.Summary = FText::FromString(Summary);
        Entry.TraditionalContext = FText::FromString(Tradition);
        Entry.bIsTraditionalMaterial = bTraditional;
        Entry.bUnlocked = bUnlocked;
        Entries.Add(Entry);
    };

    AddEntry(TEXT("rama"), TEXT("Sri Rama"), EPDKnowledgeCategory::Character,
        TEXT("Eldest son of King Dasharatha and Queen Kausalya; exemplar of Dharma, patience, and archery."),
        TEXT("Valmiki Ramayana — Bala Kanda through Yuddha Kanda."), true, true);
    AddEntry(TEXT("sita"), TEXT("Sita Devi"), EPDKnowledgeCategory::Character,
        TEXT("Daughter of King Janaka of Mithila, embodying courage, wisdom, steadfastness, and moral clarity."),
        TEXT("Valmiki Ramayana — central pillar of the epic across all Kandas."), true, false);
    AddEntry(TEXT("lakshmana"), TEXT("Lakshmana"), EPDKnowledgeCategory::Character,
        TEXT("Devoted younger brother of Rama, steadfast companion through fourteen years of exile and the war in Lanka."),
        TEXT("Valmiki Ramayana — slays Indrajit in Yuddha Kanda."), true, true);
    AddEntry(TEXT("hanuman"), TEXT("Hanuman"), EPDKnowledgeCategory::Character,
        TEXT("Son of Vayu, minister to Sugriva, whose devotion, humility, and boundless strength turn the tide in Lanka."),
        TEXT("Valmiki Ramayana — Sundara Kanda & Yuddha Kanda."), true, false);
    AddEntry(TEXT("ravana"), TEXT("Ravana"), EPDKnowledgeCategory::Character,
        TEXT("Learned yet pride-blinded ten-headed sovereign of Lanka whose choices bring catastrophe upon his realm."),
        TEXT("Valmiki Ramayana — Aranya through Yuddha Kanda."), true, false);
    AddEntry(TEXT("tataka"), TEXT("Tataka and the silent forest"), EPDKnowledgeCategory::Character,
        TEXT("Vishwamitra tells Rama of Tataka and her son Maricha. When dust hides the path, Rama and Lakshmana can no longer trust their sight. After the battle the sage entrusts Rama with celestial knowledge."),
        TEXT("Valmiki Ramayana, Bala Kanda 24-27. The dust and falling stones come from the telling. The echo zones and timing are original game mechanics."), true, false);
    AddEntry(TEXT("astras"), TEXT("Celestial Astras"), EPDKnowledgeCategory::DivineWeapon,
        TEXT("Sacred mantra-invoked weapons bestowed by Sage Vishwamitra and Agastya, governed by strict spiritual discipline."),
        TEXT("Traditional epic cosmology; gameplay energy/cooldown balancing is an original adaptation."), false, false);
    AddEntry(TEXT("ayodhya"), TEXT("Ayodhya"), EPDKnowledgeCategory::Location,
        TEXT("Capital of Kosala on the banks of the Sarayu river, renowned for justice, learning, and royal architecture."),
        TEXT("Valmiki Ramayana — Bala Kanda."), true, true);
    AddEntry(TEXT("uttara_kanda"), TEXT("Uttara Kanda Tradition"), EPDKnowledgeCategory::Teaching,
        TEXT("Epilogue chronicling Rama Rajya, Valmiki's hermitage, Lava and Kusha, Sita's return to Mother Earth, and Rama's departure."),
        TEXT("Included as the selected epilogue while acknowledging differing textual traditions."), true, false);
}

bool UPDKnowledgeSubsystem::UnlockEntry(FName EntryId)
{
    for (FPDKnowledgeEntry& Entry : Entries)
    {
        if (Entry.EntryId == EntryId)
        {
            const bool bWasUnlocked = Entry.bUnlocked;
            Entry.bUnlocked = true;
            return !bWasUnlocked;
        }
    }
    return false;
}

bool UPDKnowledgeSubsystem::IsEntryUnlocked(FName EntryId) const
{
    for (const FPDKnowledgeEntry& Entry : Entries)
    {
        if (Entry.EntryId == EntryId) return Entry.bUnlocked;
    }
    return false;
}

TArray<FPDKnowledgeEntry> UPDKnowledgeSubsystem::GetEntriesByCategory(EPDKnowledgeCategory Category) const
{
    TArray<FPDKnowledgeEntry> Out;
    for (const FPDKnowledgeEntry& Entry : Entries)
    {
        if (Entry.Category == Category) Out.Add(Entry);
    }
    return Out;
}

TArray<FName> UPDKnowledgeSubsystem::GetUnlockedEntryIds() const
{
    TArray<FName> Out;
    for (const FPDKnowledgeEntry& Entry : Entries)
    {
        if (Entry.bUnlocked) Out.Add(Entry.EntryId);
    }
    return Out;
}

void UPDKnowledgeSubsystem::RestoreUnlockedEntries(const TArray<FName>& EntryIds)
{
    Entries.Reset();
    SeedLoreEntries();
    for (FPDKnowledgeEntry& Entry : Entries)
    {
        if (EntryIds.Contains(Entry.EntryId))
        {
            Entry.bUnlocked = true;
        }
    }
}
