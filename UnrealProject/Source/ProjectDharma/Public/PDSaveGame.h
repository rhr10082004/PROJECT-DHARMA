#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "PDQuestTypes.h"
#include "PDCombatTypes.h"
#include "PDSaveGame.generated.h"

UCLASS()
class PROJECTDHARMA_API UPDSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, SaveGame) FString SaveVersion = TEXT("2");
    UPROPERTY(VisibleAnywhere, SaveGame) FString CheckpointId;
    UPROPERTY(VisibleAnywhere, SaveGame) FVector PlayerLocation = FVector::ZeroVector;
    UPROPERTY(VisibleAnywhere, SaveGame) FRotator PlayerRotation = FRotator::ZeroRotator;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 Chapter = 1;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<int32> UnlockedChapters;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<int32> CompletedChapters;

    UPROPERTY(VisibleAnywhere, SaveGame) EPDCharacterIdentity PlayableCharacter = EPDCharacterIdentity::Rama;
    UPROPERTY(VisibleAnywhere, SaveGame) ERamaAppearanceStage RamaAppearanceStage = ERamaAppearanceStage::RoyalTraining;

    UPROPERTY(VisibleAnywhere, SaveGame) float Health = 100.f;
    UPROPERTY(VisibleAnywhere, SaveGame) float Stamina = 100.f;
    UPROPERTY(VisibleAnywhere, SaveGame) float DivineEnergy = 100.f;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 Level = 1;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 Experience = 0;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 SkillPoints = 1;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FName> UnlockedSkills;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FName> UnlockedKnowledgeIds;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> CompletedQuests;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> StoryDecisions;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> Inventory;
    UPROPERTY(VisibleAnywhere, SaveGame) TMap<FString, int32> Relationships;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FPDQuestProgress> QuestProgress;
    UPROPERTY(VisibleAnywhere, SaveGame) float DharmaBalance = 0.f;
    UPROPERTY(VisibleAnywhere, SaveGame) TArray<FString> DefeatedBosses;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 HealingCharges = 3;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 UnbankedResolveCurrency = 0;
    UPROPERTY(SaveGame) TMap<EPDArrowType, int32> SavedQuiver;
    UPROPERTY(SaveGame) EPDArrowType SavedArrowType = EPDArrowType::Standard;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 RangedAmmo = 40;
    UPROPERTY(VisibleAnywhere, SaveGame) int32 ReserveRangedAmmo = 80;
    UPROPERTY(VisibleAnywhere, SaveGame) FString EquippedWeaponId = TEXT("royal_bow");

    UPROPERTY(VisibleAnywhere, SaveGame) float MouseSensitivityX = 1.f;
    UPROPERTY(VisibleAnywhere, SaveGame) float MouseSensitivityY = 1.f;
    UPROPERTY(VisibleAnywhere, SaveGame) float AimSensitivity = 0.72f;
    UPROPERTY(VisibleAnywhere, SaveGame) bool bToggleAim = false;
    UPROPERTY(VisibleAnywhere, SaveGame) bool bInvertMouseX = false;
    UPROPERTY(VisibleAnywhere, SaveGame) bool bInvertMouseY = false;
};
