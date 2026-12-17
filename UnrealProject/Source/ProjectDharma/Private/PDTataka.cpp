#include "PDTataka.h"
#include "PDGroveRules.h"
#include "PDCharacter.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWave.h"
#include "PDAudioSubsystem.h"
#include "PDGameMode.h"
#include "PDKnowledgeSubsystem.h"
#include "PDWorldSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "LevelSequence.h"
#include "LevelSequenceActor.h"
#include "LevelSequencePlayer.h"

using FForestCycle = DharmaForest::Cycle;
using EForestStage = DharmaForest::Stage;
using EForestMove = DharmaForest::Move;

APDTataka::APDTataka()
{
    EnemyDisplayName = FText::FromString(TEXT("Tataka"));
    EncounterId = TEXT("tataka");
    PreferredCombatDistance = 100.f;
    Archetype = EPDEnemyArchetype::SupernaturalCreature;
    bCanBlockFrontalAttacks = false;
}

void APDTataka::BeginPlay()
{
    Super::BeginPlay();
    Origin = GetActorTransform();
    for (const TCHAR* Id : {TEXT("Sweep"), TEXT("DustVeil"), TEXT("Echo"), TEXT("Stonefall"), TEXT("Impact")})
    {
        const FString Path = FString::Printf(TEXT("/Game/Dharma/Forest/Audio/SW_%s.SW_%s"),Id,Id);
        if (auto* Sound = LoadObject<USoundWave>(nullptr,*Path)) ForestSounds.Add(FName(Id),Sound);
    }
}

void APDTataka::ClearWarning(bool bResolved)
{
    if (IsValid(WarningAudio)) WarningAudio->Stop();
    WarningAudio = nullptr;
    OnForestWarningCleared(bResolved);
}

void APDTataka::ReleaseCamera()
{
    if (Challenger.IsValid()) Challenger->SetBossFraming(false);
    Challenger.Reset();
}

void APDTataka::EndPlay(const EEndPlayReason::Type Reason)
{
    ReleaseCamera();
    if (IsValid(WarningAudio)) WarningAudio->Stop();
    Super::EndPlay(Reason);
}

void APDTataka::PlayScene(ULevelSequence* Sequence)
{
    if (!Sequence) return;
    FMovieSceneSequencePlaybackSettings Settings;
    Settings.bDisableMovementInput = true;
    Settings.bDisableLookAtInput = true;
    ALevelSequenceActor* Actor = nullptr;
    Movie = ULevelSequencePlayer::CreateLevelSequencePlayer(this, Sequence, Settings, Actor);
    if (Movie) Movie->Play();
}

void APDTataka::ResetEncounter()
{
    if (Movie && Movie->IsPlaying()) Movie->Stop();
    if (Cycle.State == EForestStage::Warning) ClearWarning(false);
    ReleaseCamera();
    Cycle = FForestCycle{};
    bEncounterActive = bIntroPlayed = bAttackTelegraphing = bExposedToFinisher = false;
    CurrentPhase = 1;
    CurrentPoise = MaxPoise;
    EnemyHealth = BossMaxHealth;
    SetAIState(EPDAIState::Defence);
    SetAIState(EPDAIState::Idle);
    SetActorTransform(Origin);
}

FString APDTataka::WarningText() const
{
    if (Cycle.State != EForestStage::Warning) return FString();
    switch (Cycle.Current.Action)
    {
    case EForestMove::Sweep: return TEXT("Tataka draws back");
    case EForestMove::DustVeil: return TEXT("Dust rises in a ring");
    case EForestMove::Echo: return TEXT("The earth stirs twice");
    default: return TEXT("Stonefall   /   Dodge or interrupt with a strong arrow");
    }
}

bool APDTataka::WarningFocus(FVector& Point, int32 Index) const
{
    Point = Index == 0 ? Focus : EchoPoint;
    return Cycle.State == EForestStage::Warning &&
        (Index == 0 || (Index == 1 && Cycle.Current.Action == EForestMove::Echo));
}

bool APDTataka::TickEncounter(float DeltaSeconds)
{
    if (Cycle.State == EForestStage::Finished) return true;
    auto* Mode = GetWorld()->GetAuthGameMode<APDGameMode>();
    if (!Mode) return true;
    if (Mode->DefeatedBosses.Contains(EncounterId.ToString()))
    {
        ReleaseCamera();
        Cycle.State = EForestStage::Finished;
        Destroy();
        return true;
    }
    auto* Player = Cast<APDCharacter>(UGameplayStatics::GetPlayerPawn(this,0));
    if (!Player || Player->Health <= 0.f || FVector::Dist2D(Player->GetActorLocation(),Origin.GetLocation()) > ArenaRadius)
    {
        if (bEncounterActive) ResetEncounter();
        return true;
    }
    const double Now = GetWorld()->GetTimeSeconds();
    const FVector Here = GetActorLocation();
    const FVector There = Player->GetActorLocation();
    const float Distance = FVector::Dist2D(Here,There);
    if (Cycle.State == EForestStage::Waiting)
    {
        if (Distance > EntryRadius || !HasLineOfSightToActor(Player)) return true;
        Challenger = Player;
        Mode->ForestBoss = this;
        if (auto* WorldState = GetWorld()->GetSubsystem<UPDWorldSubsystem>())
            WorldState->RegisterCheckpoint(There, Player->GetActorRotation());
        Mode->AutoSaveCheckpoint(TEXT("TatakaGrove"));
        Cycle.State = EForestStage::Intro;
        BeginBossEncounter();
        PlayScene(Introduction);
        return true;
    }
    if (Cycle.State == EForestStage::Intro)
    {
        if (Movie && Movie->IsPlaying()) return true;
        Player->SetBossFraming(true);
        EchoPoint = There;
        Cycle.State = EForestStage::Ready;
        Cycle.Deadline = Now + 1.5;
    }
    if (AIState == EPDAIState::Stagger)
    {
        if (Cycle.State == EForestStage::Warning) ClearWarning(false);
        Cycle.Interrupt(Now);
        if (Now < StaggerRecoveryTime) return true;
        bExposedToFinisher = false;
        CurrentPoise = MaxPoise;
        SetAIState(EPDAIState::Idle);
    }
    if (Now >= PoiseRegenAllowedAt) CurrentPoise = FMath::Min(MaxPoise, CurrentPoise + 12.f*DeltaSeconds);
    Cycle.Recover(Now);
    if (Cycle.State == EForestStage::Ready)
    {
        if (!HasLineOfSightToActor(Player) || Distance > EntryRadius || (CurrentPhase >= 2 && Cycle.Turn % 3 == 0 && Distance > 320.f))
        {
            SetAIState(EPDAIState::Pursuit);
            return true;
        }
        SetAIState(EPDAIState::Attack);
        Facing = (There-Here).GetSafeNormal2D();
        SetActorRotation(Facing.Rotation());
        if (!Cycle.Begin(Now,CurrentPhase,Distance < 330.f)) return true;
        bAttackTelegraphing = true;
        const auto Action = Cycle.Current.Action;
        Focus = (Action == EForestMove::Stonefall || Action == EForestMove::Echo) ? There : Here;
        const FName Cue = Action == EForestMove::Sweep ? TEXT("Sweep") :
            Action == EForestMove::DustVeil ? TEXT("DustVeil") :
            Action == EForestMove::Echo ? TEXT("Echo") : TEXT("Stonefall");
        if (auto* Sound = ForestSounds.FindRef(Cue).Get())
        {
            const auto* Mixer = GetGameInstance()->GetSubsystem<UPDAudioSubsystem>();
            const float Gain = Mixer ? Mixer->MasterVolume*Mixer->SFXVolume : 1.f;
            WarningAudio = UGameplayStatics::SpawnSound2D(this,Sound,Gain*.72f);
        }
        OnForestWarning(Cue,Focus,Cycle.Current.Radius,Cycle.Current.Warning);
        if (Action == EForestMove::Echo)
            OnForestWarning(TEXT("Afterimage"),EchoPoint,Cycle.Current.Radius,Cycle.Current.Warning);
        OnEnemyAttackTelegraph();
    }
    if (Cycle.Resolve(Now))
    {
        bAttackTelegraphing = false;
        const auto& Pattern = Cycle.Current;
        const bool bVisible = HasLineOfSightToActor(Player);
        const float Dot = FVector::DotProduct((There-Here).GetSafeNormal2D(),Facing);
        auto InZone = [&](const FVector& Center)
        {
            return FMath::Abs(There.Z-Center.Z) < 200.f &&
                DharmaForest::Connects(Pattern.Action,FVector::Dist2D(There,Center),Pattern.Radius,Dot,bVisible);
        };
        // A single resolution even if both echo areas overlap.
        const bool bHit = InZone(Focus) || (Pattern.Action == EForestMove::Echo && InZone(EchoPoint));
        EchoPoint = There;
        ClearWarning(true);
        if (auto* Mixer = GetGameInstance()->GetSubsystem<UPDAudioSubsystem>())
            Mixer->PlaySpatialSFX(ForestSounds.FindRef(FName(TEXT("Impact"))).Get(),Focus,bHit ? 1.f : .5f);
        OnEnemyAttackResolved();
        if (bHit) Player->ApplyDamageFrom(this, Pattern.Power);
    }
    return true;
}

FPDCombatHitInfo APDTataka::ApplyCombatDamage(float Damage, float InPoiseDamage, AActor* Source,
    const FVector& HitPoint, bool bIsRanged)
{
    if (!bEncounterActive || Cycle.State == EForestStage::Intro || EnemyHealth <= 0.f) return {};
    const bool bOpening = Cycle.State == EForestStage::Recovery;
    const bool bCounter = DharmaGrove::BreakStonefall(Cycle.State == EForestStage::Warning,
        Cycle.Current.Action == EForestMove::Stonefall, bIsRanged, Damage) && Source == Challenger.Get();
    const float Poise = bCounter ? MaxPoise : InPoiseDamage * (bOpening ? 1.5f : 1.f);
    const auto Hit = Super::ApplyCombatDamage(Damage, Poise, Source, HitPoint, bIsRanged);
    if (AIState == EPDAIState::Death || AIState == EPDAIState::Stagger)
    {
        if (Cycle.State == EForestStage::Warning) ClearWarning(false);
        Cycle.Interrupt(GetWorld()->GetTimeSeconds());
    }
    if (AIState == EPDAIState::Death)
    {
        Cycle.State = EForestStage::Finished;
        ReleaseCamera();
        PlayScene(Farewell);
    }
    return Hit;
}
