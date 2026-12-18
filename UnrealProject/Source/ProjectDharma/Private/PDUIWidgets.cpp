#include "PDUIWidgets.h"
#include "PDGameMode.h"
#include "PDCharacter.h"
#include "PDWeaponData.h"
#include "PDCampaignSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "InputCoreTypes.h"

void UPDStartupWidget::TriggerEnterGame()
{
    OnEnterGameTriggered();
}

FReply UPDStartupWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    if (InKeyEvent.GetKey() == EKeys::Enter || InKeyEvent.GetKey() == EKeys::Virtual_Gamepad_Accept.GetVirtualKey())
    {
        TriggerEnterGame();
        return FReply::Handled();
    }
    return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

FReply UPDStartupWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
    {
        TriggerEnterGame();
        return FReply::Handled();
    }
    return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UPDMainMenuWidget::RequestNewGame()
{
    if (APDGameMode* GM = Cast<APDGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GM->StartNewGame();
    }
}

bool UPDMainMenuWidget::RequestContinueGame()
{
    if (APDGameMode* GM = Cast<APDGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        return GM->ContinueLatestGame();
    }
    return false;
}

bool UPDMainMenuWidget::RequestLoadSlot(const FString& SlotName)
{
    if (APDGameMode* GM = Cast<APDGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        return GM->LoadPlayerProgress(SlotName);
    }
    return false;
}

bool UPDMainMenuWidget::RequestSelectChapter(int32 ChapterNumber)
{
    if (APDGameMode* GM = Cast<APDGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        return GM->LaunchChapter(ChapterNumber);
    }
    return false;
}

void UPDMainMenuWidget::RequestExitGame()
{
    UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

TArray<FPDCampaignChapterSummary> UPDMainMenuWidget::GetChapterList() const
{
    if (UGameInstance* GI = GetGameInstance())
    {
        if (UPDCampaignSubsystem* Campaign = GI->GetSubsystem<UPDCampaignSubsystem>())
        {
            return Campaign->GetAllChapters();
        }
    }
    return {};
}

bool UPDMainMenuWidget::HasContinueSave() const
{
    const APDGameMode* GM = Cast<APDGameMode>(UGameplayStatics::GetGameMode(this));
    const FString SaveSlot = GM ? GM->AutoSaveSlotName : TEXT("RamayanaAutoSave");
    return UGameplayStatics::DoesSaveGameExist(SaveSlot, 0);
}

void UPDPlayerHUDWidget::RefreshFromPlayer()
{
    const APDCharacter* Player = Cast<APDCharacter>(GetOwningPlayerPawn());
    if (!Player) return;

    CharacterName = Player->CharacterDisplayName;
    HealthPercent = Player->Health / FMath::Max(1.f, Player->MaxHealth);
    StaminaPercent = Player->Stamina / FMath::Max(1.f, Player->MaxStamina);
    DivineEnergyPercent = Player->DivineEnergy / FMath::Max(1.f, Player->MaxDivineEnergy);
    EquippedWeaponName = Player->EquippedWeapon ? Player->EquippedWeapon->DisplayName : FText::GetEmpty();
    bShowAimCrosshair = Player->bAiming;
    ArrowCount = Player->RangedAmmo;

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UPDCampaignSubsystem* Campaign = GI->GetSubsystem<UPDCampaignSubsystem>())
        {
            const FPDCampaignChapterSummary Info = Campaign->GetChapterInfo(Campaign->CurrentChapterNumber);
            CurrentObjectiveText = Info.PrimaryObjective;
        }
    }
}

void UPDPlayerHUDWidget::SetBossStatus(bool bVisible, const FText& BossName, float Health, float MaxHealth)
{
    bBossBarVisible = bVisible;
    ActiveBossName = BossName;
    BossHealthPercent = FMath::Clamp(Health / FMath::Max(1.f, MaxHealth), 0.f, 1.f);
}

void UPDPlayerHUDWidget::SetInteractionPrompt(bool bVisible, const FText& PromptText)
{
    bInteractPromptVisible = bVisible;
    InteractPromptText = PromptText;
}
