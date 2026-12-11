#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "PDQuestTypes.h"
#include "PDSaveGame.generated.h"

UCLASS()
class PROJECTDHARMA_API UPDSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    static constexpr const TCHAR* CampaignSaveVersion = TEXT("2");

    // Keep the legacy default so saves missing a version cannot be mistaken for campaign saves.
    UPROPERTY(VisibleAnywhere, SaveGame) FString SaveVersion = TEXT("1");
    UPROPERTY(VisibleAnywhere, SaveGame) FVector PlayerLocation = FVector::ZeroVector;
    UPROPERTY(VisibleAnywhere, SaveGame) FRotator PlayerRotation = FRotator::ZeroRotator;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 Chapter = 1;
    UPROPERTY(VisibleAnywhere, SaveGame) float Health = 100.f;
    UPROPERTY(VisibleAnywhere, SaveGame) float Stamina = 100.f;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 Level = 1;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 Experience = 0;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> CompletedQuests;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> StoryDecisions;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> Inventory;
    UPROPERTY(VisibleAnywhere, SaveGame) TMap<FString,int32> Relationships;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FPDQuestProgress> QuestProgress;
    UPROPERTY(VisibleAnywhere, SaveGame) float DharmaBalance = 0.f;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> DefeatedBosses;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 HealingCharges = 3;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 UnbankedResolveCurrency = 0;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 RangedAmmo = 20;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 ReserveRangedAmmo = 60;
    UPROPERTY(VisibleAnywhere, SaveGame) FString EquippedWeaponId = TEXT("ash_bow");
    UPROPERTY(VisibleAnywhere, SaveGame) float MouseSensitivityX = 1.f;
    UPROPERTY(VisibleAnywhere, SaveGame) float MouseSensitivityY = 1.f;
    UPROPERTY(VisibleAnywhere, SaveGame) float AimSensitivity = .8f;
    UPROPERTY(VisibleAnywhere, SaveGame) bool bInvertMouseX = false;
    UPROPERTY(VisibleAnywhere, SaveGame) bool bInvertMouseY = false;
};
