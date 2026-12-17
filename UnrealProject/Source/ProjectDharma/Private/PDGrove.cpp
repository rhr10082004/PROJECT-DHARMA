#include "PDGameMode.h"
#include "PDAudioSubsystem.h"
#include "PDCharacter.h"
#include "PDTataka.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"
#include "TimerManager.h"

void APDGameMode::BeginForest()
{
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
    if (Hero->Health <= 0.f || Fighting) return;
    const double Now = GetWorld()->GetTimeSeconds();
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
