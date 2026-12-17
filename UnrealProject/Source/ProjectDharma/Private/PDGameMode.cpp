#include "PDGameMode.h"
#include "PDSaveGame.h"
#include "PDCharacter.h"
#include "PDInventoryComponent.h"
#include "PDWorldSubsystem.h"
#include "PDWeaponData.h"
#include "PDQuestSubsystem.h"
#include "PDCampaignSubsystem.h"
#include "PDKnowledgeSubsystem.h"
#include "PDProgressionComponent.h"
#include "PDDharmaBalance.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Misc/PackageName.h"
#include "TimerManager.h"
#include "PDRouteHUD.h"
#include "PDFrontEnd.h"
#include "GameFramework/PlayerController.h"

APDGameMode::APDGameMode()
{
    DefaultPawnClass = APDCharacter::StaticClass();
    HUDClass = APDRouteHUD::StaticClass();
}

void APDGameMode::BeginPlay()
{
    Super::BeginPlay();
    const FString Map = UGameplayStatics::GetCurrentLevelName(this, true);
    if (Map == TEXT("OpenWorld"))
    {
        if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
        {
            if (PC->IsLocalController())
            {
                if (auto* Menu = CreateWidget<UPDFrontEnd>(PC, UPDFrontEnd::StaticClass()))
                {
                    Menu->AddToViewport(100);
                }
            }
        }
        return;
    }
    auto* Campaign = GetGameInstance()->GetSubsystem<UPDCampaignSubsystem>();
    if (!Campaign) return;
    TArray<AActor*> RouteMarkers;
    UGameplayStatics::GetAllActorsWithTag(this, TEXT("Route1"), RouteMarkers);
    if (!RouteMarkers.IsEmpty())
    {
        // A diagnostic level must never consume a pending campaign save or overwrite it.
        Campaign->PendingChapter = 0;
        Campaign->PendingSave = nullptr;
        Campaign->bStartFresh = Campaign->bResumeCheckpoint = false;
        if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
        {
            PC->SetInputMode(FInputModeGameOnly());
            PC->bShowMouseCursor = false;
        }
    }
    if (Campaign->PendingChapter > 0)
    {
        const int32 Target = Campaign->PendingChapter;
        const auto Info = Campaign->GetChapterInfo(Target);
        const bool bDestination = FPackageName::GetShortName(Info.TargetMapPath) == Map;
        Campaign->PendingChapter = 0;
        if (bDestination)
        {
            if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
            {
                PC->SetInputMode(FInputModeGameOnly());
                PC->bShowMouseCursor = false;
            }
            if (Campaign->bStartFresh)
            {
                StartNewGame();
            }
            else if (Campaign->bResumeCheckpoint && Campaign->PendingSave)
            {
                ApplyProgress(Campaign->PendingSave.Get(), false);
            }
            else
            {
                if (const UPDSaveGame* Saved = Campaign->PendingSave.Get())
                {
                    Campaign->RestoreCampaignState(Saved->Chapter, Saved->UnlockedChapters, Saved->CompletedChapters);
                }
                LaunchChapter(Target);
            }
        }
        Campaign->PendingSave = nullptr;
        Campaign->bStartFresh = Campaign->bResumeCheckpoint = false;
    }
    if (RouteMarkers.IsEmpty())
    {
        if (Map == TEXT("L_Ayodhya")) BeginRoyalEducation();
        // A standalone editor launch of an authored map has no pending menu request.
        if (Map == TEXT("L_DandakaForest") && CurrentChapter != 2)
        {
            AutoSaveSlotName = TEXT("RamayanaForestReview");
            if (!ContinueLatestGame())
            {
                Campaign->RestoreCampaignState(2, {1,2}, {});
                ApplyChapter(Campaign);
            }
        }
        if (Map == TEXT("L_DandakaForest") && CurrentChapter == 2) BeginForest();
        return;
    }
    // Walkthrough maps are isolated from the story campaign and its autosave.
    for (int32 Stop = 1; Stop <= 3; ++Stop)
    {
        TArray<AActor*> Found;
        const FName Tag(*FString::Printf(TEXT("Route%d"), Stop));
        UGameplayStatics::GetAllActorsWithTag(this, Tag, Found);
        if (Found.Num() != 1 || Found[0]->Tags.Num() < 2) return;
        RouteStops.Add(TWeakObjectPtr<AActor>(Found[0]));
    }
    for (const auto& Chapter : Campaign->GetAllChapters())
    {
        if (FPackageName::GetShortName(Chapter.TargetMapPath) != Map) continue;
        AutoSaveSlotName = TEXT("RamayanaWalkthrough");
        bWalkthrough = true;
        RouteTitle = Chapter.Region.ToString();
        CurrentChapter = Chapter.ChapterNumber;
        NextRouteMap = Campaign->GetChapterInfo(CurrentChapter + 1).TargetMapPath;
        GetWorldTimerManager().SetTimer(RouteTimer, this, &APDGameMode::CheckRoute, 0.1f, true);
        break;
    }
}

void APDGameMode::CheckRoute()
{
    auto* Player = Cast<APDCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
    AActor* Stop = RouteStops[RouteIndex].Get();
    if (!Player || !Stop) return;
    const auto* Campaign = GetGameInstance()->GetSubsystem<UPDCampaignSubsystem>();
    const auto Info = Campaign->GetChapterInfo(CurrentChapter);
    if (Player->CurrentStoryChapter != CurrentChapter || Player->CharacterIdentity != Info.LeadCharacter)
    {
        Player->CurrentStoryChapter = CurrentChapter;
        Player->SetPlayableCharacterIdentity(Info.LeadCharacter, Info.RamaStage);
    }
    const FVector Target = Stop->GetActorLocation();
    if (FVector::Dist2D(Player->GetActorLocation(), Target) > 165) return;
    if (++RouteIndex < RouteStops.Num()) return;
    GetWorldTimerManager().ClearTimer(RouteTimer);
    if (!NextRouteMap.IsEmpty() && FPackageName::DoesPackageExist(NextRouteMap))
    {
        UGameplayStatics::OpenLevel(this, FName(*NextRouteMap));
        return;
    }
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->ClientMessage(NextRouteMap.IsEmpty() ? TEXT("RAMAYANA walkthrough complete") : TEXT("Next map missing"));
    }
}

void APDGameMode::StartNewGame()
{
    ApplyProgress(GetDefault<UPDSaveGame>(), true);
    SavePlayerProgress(AutoSaveSlotName);
}

bool APDGameMode::ContinueLatestGame()
{
    if (!UGameplayStatics::DoesSaveGameExist(AutoSaveSlotName, 0))
    {
        return false;
    }
    return LoadPlayerProgress(AutoSaveSlotName);
}

bool APDGameMode::AutoSaveCheckpoint(const FString& CheckpointId)
{
    return WriteProgress(AutoSaveSlotName, CheckpointId);
}

bool APDGameMode::SavePlayerProgress(const FString& SlotName)
{
    return WriteProgress(SlotName, FString());
}

bool APDGameMode::WriteProgress(const FString& SlotName, const FString& CheckpointId)
{
    UPDSaveGame* Save = Cast<UPDSaveGame>(UGameplayStatics::CreateSaveGameObject(UPDSaveGame::StaticClass()));
    if (!Save) return false;
    Save->CheckpointId = CheckpointId;
    Save->Chapter = FMath::Clamp(CurrentChapter, 1, 10);
    if (UGameInstance* GI = GetGameInstance())
    {
        if (const UPDCampaignSubsystem* Campaign = GI->GetSubsystem<UPDCampaignSubsystem>())
        {
            const auto Info = Campaign->GetChapterInfo(Save->Chapter);
            Save->PlayableCharacter = Info.LeadCharacter;
            Save->RamaAppearanceStage = Info.RamaStage;
        }
    }

    if (APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0))
    {
        Save->PlayerLocation = Player->GetActorLocation();
        Save->PlayerRotation = Player->GetActorRotation();
        if (const APDCharacter* Character = Cast<APDCharacter>(Player))
        {
            Save->PlayableCharacter = Character->CharacterIdentity;
            Save->RamaAppearanceStage = Character->RamaAppearanceStage;
            Save->Health = Character->Health;
            Save->Stamina = Character->Stamina;
            Save->DivineEnergy = Character->DivineEnergy;
            Save->HealingCharges = Character->HealingCharges;
            Save->UnbankedResolveCurrency = Character->UnbankedResolveCurrency;
            Save->RangedAmmo = Character->RangedAmmo;
            if (Character->InventoryComponent)
            {
                Save->SavedQuiver = Character->InventoryComponent->QuiverArrows;
                Save->SavedArrowType = Character->SelectedArrowType;
            }
            Save->ReserveRangedAmmo = Character->ReserveRangedAmmo;
            Save->MouseSensitivityX = Character->MouseSensitivityX;
            Save->MouseSensitivityY = Character->MouseSensitivityY;
            Save->AimSensitivity = Character->AimSensitivity;
            Save->bToggleAim = Character->bToggleAim;
            Save->bInvertMouseX = Character->bInvertMouseX;
            Save->bInvertMouseY = Character->bInvertMouseY;
            if (Character->EquippedWeapon)
            {
                Save->EquippedWeaponId = Character->EquippedWeapon->WeaponId.ToString();
            }
            if (Character->ProgressionComponent)
            {
                Save->Level = Character->ProgressionComponent->Level;
                Save->Experience = Character->ProgressionComponent->Experience;
                Save->SkillPoints = Character->ProgressionComponent->SkillPoints;
                Save->UnlockedSkills = Character->ProgressionComponent->GetUnlockedSkillIds();
            }
        }
    }

    Save->DefeatedBosses = DefeatedBosses;

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UPDQuestSubsystem* Quests = GI->GetSubsystem<UPDQuestSubsystem>())
        {
            Save->QuestProgress = Quests->GetAllProgress();
        }
        if (UPDCampaignSubsystem* Campaign = GI->GetSubsystem<UPDCampaignSubsystem>())
        {
            for (const FPDCampaignChapterSummary& Entry : Campaign->GetAllChapters())
            {
                if (Entry.bUnlocked) Save->UnlockedChapters.Add(Entry.ChapterNumber);
                if (Entry.bCompleted) Save->CompletedChapters.Add(Entry.ChapterNumber);
            }
        }
        if (UPDKnowledgeSubsystem* Knowledge = GI->GetSubsystem<UPDKnowledgeSubsystem>())
        {
            Save->UnlockedKnowledgeIds = Knowledge->GetUnlockedEntryIds();
        }
        if (UPDDharmaBalance* Dharma = GI->GetSubsystem<UPDDharmaBalance>())
        {
            Save->DharmaBalance = Dharma->GetBalance();
            Save->StoryDecisions = Dharma->RecordedConsequences;
        }
    }

    return UGameplayStatics::SaveGameToSlot(Save, SlotName, 0);
}

bool APDGameMode::LoadPlayerProgress(const FString& SlotName)
{
    UPDSaveGame* Save = Cast<UPDSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
    if (!Save) return false;

    ApplyProgress(Save, false);
    return true;
}

void APDGameMode::ApplyProgress(const UPDSaveGame* Save, bool bNewGame)
{
    CurrentChapter = FMath::Clamp(Save->Chapter, 1, 10);
    DefeatedBosses = Save->DefeatedBosses;

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UPDQuestSubsystem* Quests = GI->GetSubsystem<UPDQuestSubsystem>())
        {
            Quests->RestoreProgress(Save->QuestProgress);
        }
        if (UPDCampaignSubsystem* Campaign = GI->GetSubsystem<UPDCampaignSubsystem>())
        {
            Campaign->RestoreCampaignState(CurrentChapter, Save->UnlockedChapters, Save->CompletedChapters);
        }
        if (UPDKnowledgeSubsystem* Knowledge = GI->GetSubsystem<UPDKnowledgeSubsystem>())
        {
            Knowledge->RestoreUnlockedEntries(Save->UnlockedKnowledgeIds);
        }
        if (UPDDharmaBalance* Dharma = GI->GetSubsystem<UPDDharmaBalance>())
        {
            Dharma->Balance = FMath::Clamp(Save->DharmaBalance, -100.f, 100.f);
            Dharma->RecordedConsequences = Save->StoryDecisions;
        }
    }

    if (APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0))
    {
        if (!Save->PlayerLocation.IsNearlyZero())
        {
            Player->SetActorLocation(Save->PlayerLocation);
            Player->SetActorRotation(Save->PlayerRotation);
            if (auto* State = GetWorld()->GetSubsystem<UPDWorldSubsystem>())
                State->RegisterCheckpoint(Save->PlayerLocation, Save->PlayerRotation);
        }
        if (APDCharacter* Character = Cast<APDCharacter>(Player))
        {
            Character->CurrentStoryChapter = CurrentChapter;
            Character->SetPlayableCharacterIdentity(Save->PlayableCharacter, Save->RamaAppearanceStage);
            Character->Health = FMath::Clamp(Save->Health, 1.f, Character->MaxHealth);
            Character->Stamina = FMath::Clamp(Save->Stamina, 0.f, Character->MaxStamina);
            Character->DivineEnergy = FMath::Clamp(Save->DivineEnergy, 0.f, Character->MaxDivineEnergy);
            Character->Level = FMath::Max(1, Save->Level);
            Character->HealingCharges = FMath::Clamp(Save->HealingCharges, 0, 10);
            Character->UnbankedResolveCurrency = FMath::Max(0, Save->UnbankedResolveCurrency);
            Character->RangedAmmo = FMath::Clamp(Save->RangedAmmo, 0, Character->MaxRangedAmmo);
            if (auto* Inventory = Character->InventoryComponent.Get())
            {
                if (Save->SavedQuiver.IsEmpty())
                {
                    Inventory->QuiverArrows.Add(EPDArrowType::Standard, Character->RangedAmmo);
                    Character->SelectedArrowType = EPDArrowType::Standard;
                }
                else
                {
                    Inventory->QuiverArrows = Save->SavedQuiver;
                    Character->SelectedArrowType = Save->SavedArrowType;
                }
                Character->RangedAmmo = Inventory->GetArrowCount(Character->SelectedArrowType);
                Character->bArrowNocked = Character->RangedAmmo > 0;
            }
            Character->ReserveRangedAmmo = FMath::Max(0, Save->ReserveRangedAmmo);
            if (!bNewGame)
            {
                Character->MouseSensitivityX = FMath::Clamp(Save->MouseSensitivityX, 0.1f, 4.f);
                Character->MouseSensitivityY = FMath::Clamp(Save->MouseSensitivityY, 0.1f, 4.f);
                Character->AimSensitivity = FMath::Clamp(Save->AimSensitivity, 0.1f, 2.f);
                Character->bToggleAim = Save->bToggleAim;
                Character->bInvertMouseX = Save->bInvertMouseX;
                Character->bInvertMouseY = Save->bInvertMouseY;
            }

            if (Character->ProgressionComponent)
            {
                Character->ProgressionComponent->Level = FMath::Max(1, Save->Level);
                Character->ProgressionComponent->Experience = FMath::Max(0, Save->Experience);
                Character->ProgressionComponent->SkillPoints = FMath::Max(0, Save->SkillPoints);
                Character->ProgressionComponent->RestoreUnlockedSkills(Save->UnlockedSkills);
            }

            for (const TObjectPtr<UPDWeaponData>& Weapon : Character->WeaponLoadout)
            {
                if (Weapon && Weapon->WeaponId.ToString() == Save->EquippedWeaponId)
                {
                    Character->EquippedWeapon = Weapon;
                    break;
                }
            }
        }
    }
}

void APDGameMode::AdvanceChapter()
{
    UGameInstance* GI = GetGameInstance();
    auto* Campaign = GI ? GI->GetSubsystem<UPDCampaignSubsystem>() : nullptr;
    if (!Campaign || !Campaign->CompleteCurrentChapter()) return;
    ApplyChapter(Campaign);
    SavePlayerProgress(AutoSaveSlotName);
}

void APDGameMode::ApplyChapter(const UPDCampaignSubsystem* Campaign)
{
    CurrentChapter = Campaign->CurrentChapterNumber;
    if (APDCharacter* Character = Cast<APDCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        const auto Info = Campaign->GetChapterInfo(CurrentChapter);
        Character->CurrentStoryChapter = CurrentChapter;
        Character->SetPlayableCharacterIdentity(Info.LeadCharacter, Info.RamaStage);
    }
}

bool APDGameMode::LaunchChapter(int32 ChapterNumber)
{
    if (UGameInstance* GI = GetGameInstance())
    {
        if (UPDCampaignSubsystem* Campaign = GI->GetSubsystem<UPDCampaignSubsystem>())
        {
            if (!Campaign->SelectChapter(ChapterNumber)) return false;
            ApplyChapter(Campaign);
            return true;
        }
    }
    return false;
}

void APDGameMode::RecordBossDefeated(const FString& BossId)
{
    if (BossId.IsEmpty() || DefeatedBosses.Contains(BossId)) return;
    if (BossId == TEXT("tataka"))
    {
        GroveVictoryTime = GetWorld()->GetTimeSeconds();
        if (auto* Journal = GetGameInstance()->GetSubsystem<UPDKnowledgeSubsystem>())
        {
            Journal->UnlockEntry(TEXT("tataka"));
            Journal->UnlockEntry(TEXT("astras"));
        }
    }
    DefeatedBosses.AddUnique(BossId);
    if (BossId == TEXT("tataka")) ReconcileGroveVictory();
    AutoSaveCheckpoint(FString::Printf(TEXT("BossDefeated_%s"), *BossId));
}
