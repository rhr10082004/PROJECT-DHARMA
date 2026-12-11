#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDCombatTypes.h"
#include "PDChapterTypes.generated.h"

UENUM(BlueprintType)
enum class EPDChapter : uint8
{
    // Keep these values in place: existing assets may serialize their numeric IDs.
    ForgottenForest UMETA(Hidden),
    TempleOfKnowledge UMETA(Hidden),
    TrialOfCourage UMETA(Hidden),
    KingdomOfChoices UMETA(Hidden),
    PathOfDharma UMETA(Hidden),
    BirthOfRama,
    WarriorsJourney,
    Swayamvara,
    FourteenYearExile,
    AbductionOfSita,
    AllianceOfKishkindha,
    SearchForSita,
    BridgeToLanka,
    GreatWarOfLanka,
    ReturnOfRama
};

USTRUCT(BlueprintType)
struct FPDCampaignChapterSummary
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 ChapterNumber = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EPDChapter ChapterEnum = EPDChapter::BirthOfRama;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Title;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Region;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText PrimaryObjective;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Synopsis;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EPDCharacterIdentity LeadCharacter = EPDCharacterIdentity::Rama;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) ERamaAppearanceStage RamaStage = ERamaAppearanceStage::RoyalTraining;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName StartingQuestId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FName> RequiredBosses;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName MusicThemeId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FString TargetMapPath;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bUnlocked = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bCompleted = false;
};

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDChapterData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 ChapterNumber = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) EPDChapter Chapter = EPDChapter::BirthOfRama;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText RegionName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Objective;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Synopsis;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) EPDCharacterIdentity LeadCharacter = EPDCharacterIdentity::Rama;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftObjectPtr<UWorld> LevelAsset;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> RequiredBosses;
};
