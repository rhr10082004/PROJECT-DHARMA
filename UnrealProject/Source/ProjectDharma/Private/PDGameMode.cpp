#include "PDGameMode.h"
#include "PDSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "PDCharacter.h"
#include "PDWeaponData.h"
#include "PDQuestSubsystem.h"
#include "Engine/GameInstance.h"

namespace
{
    constexpr int32 FirstChapter = static_cast<int32>(EPDChapter::BirthOfRama);
    constexpr int32 LastChapter = static_cast<int32>(EPDChapter::ReturnOfRama);
}

APDGameMode::APDGameMode()
{
    DefaultPawnClass = APDCharacter::StaticClass();
}

bool APDGameMode::SavePlayerProgress(const FString& SlotName)
{
    const APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player || SlotName.IsEmpty()) return false;

    UPDSaveGame* Save = Cast<UPDSaveGame>(UGameplayStatics::CreateSaveGameObject(UPDSaveGame::StaticClass()));
    if (!Save) return false;
    Save->SaveVersion = UPDSaveGame::CampaignSaveVersion;
    Save->PlayerLocation = Player->GetActorLocation();
    Save->PlayerRotation = Player->GetActorRotation();
    if (const APDCharacter* Character = Cast<APDCharacter>(Player))
    {
        Save->Health = Character->Health;
        Save->Stamina = Character->Stamina;
        Save->Level = Character->Level;
        Save->HealingCharges = Character->HealingCharges;
        Save->UnbankedResolveCurrency = Character->UnbankedResolveCurrency;
        Save->RangedAmmo = Character->RangedAmmo;
        Save->ReserveRangedAmmo = Character->ReserveRangedAmmo;
        Save->MouseSensitivityX = Character->MouseSensitivityX;
        Save->MouseSensitivityY = Character->MouseSensitivityY;
        Save->AimSensitivity = Character->AimSensitivity;
        Save->bInvertMouseX = Character->bInvertMouseX;
        Save->bInvertMouseY = Character->bInvertMouseY;
        if (Character->EquippedWeapon)
            Save->EquippedWeaponId = Character->EquippedWeapon->WeaponId.ToString();
    }
    Save->Chapter = CurrentChapter;
    if (UGameInstance* GameInstance = GetGameInstance())
        if (UPDQuestSubsystem* Quests = GameInstance->GetSubsystem<UPDQuestSubsystem>())
            Save->QuestProgress = Quests->GetAllProgress();
    return UGameplayStatics::SaveGameToSlot(Save, SlotName, 0);
}

bool APDGameMode::LoadPlayerProgress(const FString& SlotName)
{
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player || SlotName.IsEmpty()) return false;

    const UPDSaveGame* Save = Cast<UPDSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
    if (!Save) return false;
    const bool bLegacySave = Save->SaveVersion == TEXT("1");
    if (!bLegacySave && Save->SaveVersion != UPDSaveGame::CampaignSaveVersion) return false;

    // The fictional chapters, quest IDs and world coordinates have no canonical equivalents.
    // Import settings only, and require a fresh Chapter 1 session for a legacy import.
    if (bLegacySave && CurrentChapter != FirstChapter) return false;

    if (APDCharacter* Character = Cast<APDCharacter>(Player))
    {
        Character->MouseSensitivityX = FMath::Clamp(Save->MouseSensitivityX, .1f, 4.f);
        Character->MouseSensitivityY = FMath::Clamp(Save->MouseSensitivityY, .1f, 4.f);
        Character->AimSensitivity = FMath::Clamp(Save->AimSensitivity, .1f, 2.f);
        Character->bInvertMouseX = Save->bInvertMouseX;
        Character->bInvertMouseY = Save->bInvertMouseY;
    }
    if (bLegacySave) return true;

    CurrentChapter = FMath::Clamp(Save->Chapter, FirstChapter, LastChapter);
    if (UGameInstance* GameInstance = GetGameInstance())
        if (UPDQuestSubsystem* Quests = GameInstance->GetSubsystem<UPDQuestSubsystem>())
            Quests->RestoreProgress(Save->QuestProgress);

    Player->SetActorLocationAndRotation(Save->PlayerLocation, Save->PlayerRotation);
    if (APDCharacter* Character = Cast<APDCharacter>(Player))
    {
        Character->Health = FMath::Clamp(Save->Health, 1.f, Character->MaxHealth);
        Character->Stamina = FMath::Clamp(Save->Stamina, 0.f, Character->MaxStamina);
        Character->Level = FMath::Max(1, Save->Level);
        Character->HealingCharges = FMath::Clamp(Save->HealingCharges, 0, 10);
        Character->UnbankedResolveCurrency = FMath::Max(0, Save->UnbankedResolveCurrency);
        Character->RangedAmmo = FMath::Clamp(Save->RangedAmmo, 0, Character->MaxRangedAmmo);
        Character->ReserveRangedAmmo = FMath::Max(0, Save->ReserveRangedAmmo);
        for (const TObjectPtr<UPDWeaponData>& Weapon : Character->WeaponLoadout)
        {
            if (Weapon && Weapon->WeaponId.ToString() == Save->EquippedWeaponId)
            {
                Character->EquippedWeapon = Weapon;
                break;
            }
        }
    }
    return true;
}

void APDGameMode::AdvanceChapter()
{
    CurrentChapter = FMath::Min(CurrentChapter + 1, LastChapter);
}
