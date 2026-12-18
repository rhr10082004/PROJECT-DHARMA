#include "PDGameMode.h"
#include "PDAudioSubsystem.h"
#include "PDGroveRules.h"
#include "PDQuestSubsystem.h"
#include "PDProgressionComponent.h"
#include "PDWorldSubsystem.h"
#include "PDCharacter.h"
#include "PDTataka.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"
#include "TimerManager.h"

namespace DharmaGrove
{
static const FName QuestId(TEXT("the-silent-grove"));
static constexpr double Reach = 325.;
}

void APDGameMode::BeginForest()
{
    auto* Quests = GetGameInstance()->GetSubsystem<UPDQuestSubsystem>();
    if (!Quests) return;
    auto Find = [this](FName Tag) -> AActor*
    {
        TArray<AActor*> Matches;
        UGameplayStatics::GetAllActorsWithTag(this,Tag,Matches);
        if (Matches.Num() == 1) return Matches[0];
        UE_LOG(LogTemp, Error, TEXT("Expected exactly one forest actor tagged %s"), *Tag.ToString());
        return nullptr;
    };
    GroveTree = Find(TEXT("Grove.Tree"));
    GroveCompanion = Find(TEXT("Grove.Lakshmana"));
    if (!DefeatedBosses.Contains(TEXT("tataka"))) GroveOpponent = Find(TEXT("Grove.Tataka"));
    bForestActive = true;
    UPDQuestData* Quest = NewObject<UPDQuestData>(this);
    Quest->QuestId = DharmaGrove::QuestId;
    Quest->Title = FText::FromString(TEXT("The Silent Grove"));
    Quest->ObjectiveIds = {FName(TEXT("Grove.Tree")), FName(TEXT("Grove.Tataka")), FName(TEXT("Grove.Lakshmana"))};
    Quests->BeginQuest(Quest);
    ReconcileGroveVictory();
    ForestStartTime = GetWorld()->GetTimeSeconds();
    auto StartBed = [this](const TCHAR* Path) -> UAudioComponent*
    {
        auto* Sound = LoadObject<USoundWave>(nullptr, Path);
        return Sound ? UGameplayStatics::SpawnSound2D(this,Sound,.001f) : nullptr;
    };
    CanopyAudio = StartBed(TEXT("/Game/Dharma/Forest/Audio/SW_Canopy.SW_Canopy"));
    RiverAudio = StartBed(TEXT("/Game/Dharma/Forest/Audio/SW_River.SW_River"));
    GetWorldTimerManager().SetTimer(ForestTimer,this,&APDGameMode::UpdateForest,.15f,true,0.f);
}

void APDGameMode::UpdateForest()
{
    const auto* Hero = Cast<APDCharacter>(UGameplayStatics::GetPlayerPawn(this,0));
    if (!Hero) return;
    const auto* Boss = ForestBoss.Get();
    const bool Fighting = Boss && Boss->bEncounterActive;
    const auto* Mixer = GetGameInstance()->GetSubsystem<UPDAudioSubsystem>();
    const float Gain = Mixer ? Mixer->MasterVolume * Mixer->SFXVolume : 1.f;
    const FVector P = Hero->GetActorLocation() * .01;
    // Match the generated river's centre line, attenuating the bed inland.
    const double Bank = -40. + 10.*FMath::Sin(P.Y/38.) + 7.*FMath::Sin(P.Y/21.);
    const float Water = 1.f - FMath::SmoothStep(4.f,65.f,float(FMath::Abs(P.X-Bank)));
    if (IsValid(CanopyAudio)) CanopyAudio->SetVolumeMultiplier(Gain*(Fighting ? .09f : .32f));
    if (IsValid(RiverAudio)) RiverAudio->SetVolumeMultiplier(Gain*Water*(Fighting ? .13f : .48f));

    ForestCaption.Reset();
    ForestObjective.Reset();
    GroveGoal.Reset();
    if (!Fighting && Hero->Health > 0.f) TrackForestObjective(Hero);
    if (Hero->Health <= 0.f || Fighting) return;
    const double Now = GetWorld()->GetTimeSeconds();
    if (Now < DialogueUntil)
    {
        ForestCaption = DialogueLine;
        return;
    }
    if (DefeatedBosses.Contains(TEXT("tataka")))
    {
        if (GroveVictoryTime < 0.) return;
        const double Age = Now-GroveVictoryTime;
        if (Age < 2.) return;
        if (Age < 7.) ForestCaption = TEXT("Lakshmana   Listen, brother. The birds have returned.");
        else if (Age < 13.) ForestCaption = TEXT("Rama   May those who pass through this grove walk without fear.");
        else if (Age < 20.) ForestCaption = TEXT("Vishwamitra   Come, Rama. I will teach you to summon the astras and to call them back.");
        else if (Age < 25.) ForestCaption = TEXT("Journal updated    /    Tataka and the astras");
        return;
    }
    const double Elapsed = Now-ForestStartTime;
    if (Elapsed < 5.) ForestCaption = TEXT("Vishwamitra   Stay by the river. The path bends east beyond the trees.");
    else if (Elapsed < 10.) ForestCaption = TEXT("Lakshmana   No footprints here, Rama. Even the deer have turned back.");
    else if (Elapsed < 15.) ForestCaption = TEXT("Follow the trail to Tataka's grove");
}

void APDGameMode::ReconcileGroveVictory()
{
    if (!bForestActive || !DefeatedBosses.Contains(TEXT("tataka"))) return;
    auto* Quests = GetGameInstance()->GetSubsystem<UPDQuestSubsystem>();
    if (!Quests) return;
    const int32 Step = Quests->GetActiveObjective(DharmaGrove::QuestId);
    const int32 Goal = DharmaGrove::Next(Step,DharmaGrove::Event::Defeat,true,false);
    for (int32 Index = Step; Index < Goal; ++Index)
    {
        if (!Quests->AdvanceObjective(DharmaGrove::QuestId)) break;
    }
}

void APDGameMode::TrackForestObjective(const APDCharacter* Hero)
{
    const auto* Quests = GetGameInstance()->GetSubsystem<UPDQuestSubsystem>();
    if (!Quests) return;
    const int32 Step = Quests->GetActiveObjective(DharmaGrove::QuestId);
    const TCHAR* Instruction = nullptr;
    switch (Step)
    {
    case DharmaGrove::Tree:
        GroveGoal = GroveTree;
        Instruction = TEXT("Inspect the fallen tree");
        break;
    case DharmaGrove::Fight:
        GroveGoal = GroveOpponent;
        Instruction = TEXT("Confront Tataka in the clearing");
        break;
    case DharmaGrove::Return:
        GroveGoal = GroveCompanion;
        Instruction = TEXT("Speak with Lakshmana");
        break;
    default: return;
    }
    const AActor* Target = GroveGoal.Get();
    if (!Target) return;
    const FVector Delta = Target->GetActorLocation()-Hero->GetActorLocation();
    const bool CanUse = Step != DharmaGrove::Fight && Delta.Size() <= DharmaGrove::Reach;
    const TCHAR* Direction = FMath::Abs(Delta.X)>FMath::Abs(Delta.Y)
        ? (Delta.X>0 ? TEXT("east") : TEXT("west")) : (Delta.Y>0 ? TEXT("north") : TEXT("south"));
    const FString Hint = CanUse ? FString(TEXT("[E]")) :
        FString::Printf(TEXT("%d m %s"),FMath::CeilToInt32(Delta.Size2D()*.01),Direction);
    ForestObjective = FString::Printf(TEXT("The Silent Grove    /    %s    %s"),Instruction,*Hint);
}

bool APDGameMode::TryForestInteraction(APDCharacter* Hero)
{
    if (!bForestActive || !Hero || CurrentChapter != 2 || Hero->Health <= 0.f ||
        (ForestBoss.IsValid() && ForestBoss->bEncounterActive)) return false;
    auto* Quests = GetGameInstance()->GetSubsystem<UPDQuestSubsystem>();
    if (!Quests) return false;
    const int32 Step = Quests->GetActiveObjective(DharmaGrove::QuestId);
    const bool Inspect = Step == DharmaGrove::Tree;
    AActor* Target = Inspect ? GroveTree.Get() : GroveCompanion.Get();
    if (!Target) return false;
    const bool Nearby = FVector::Dist(Target->GetActorLocation(),Hero->GetActorLocation()) <= DharmaGrove::Reach;
    const auto Action = Inspect ? DharmaGrove::Event::Inspect : DharmaGrove::Event::Speak;
    const int32 Next = DharmaGrove::Next(Step,Action,DefeatedBosses.Contains(TEXT("tataka")),Nearby);
    if (Next == Step || !Quests->AdvanceObjective(DharmaGrove::QuestId)) return false;
    if (Next == DharmaGrove::Complete)
    {
        if (Hero->ProgressionComponent) Hero->ProgressionComponent->AddExperience(100);
        DialogueLine = TEXT("Lakshmana   I can hear the river again. Come, brother.   /   The Silent Grove complete   +100 XP");
        GroveVictoryTime = -1.;
    }
    else
    {
        DialogueLine = TEXT("Lakshmana   The bark is still wet. Something huge passed this way. Look north.");
    }
    DialogueUntil = GetWorld()->GetTimeSeconds()+6.;
    if (auto* Checkpoints = GetWorld()->GetSubsystem<UPDWorldSubsystem>())
        Checkpoints->RegisterCheckpoint(Hero->GetActorLocation(),Hero->GetActorRotation());
    if (!AutoSaveCheckpoint(Inspect ? TEXT("GroveTrail") : TEXT("GroveRestored")))
        DialogueLine += TEXT("   /   Checkpoint could not be saved");
    return true;
}
