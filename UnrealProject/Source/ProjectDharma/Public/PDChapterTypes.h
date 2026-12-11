#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDChapterTypes.generated.h"

UENUM(BlueprintType)
enum class EPDChapter : uint8
{
    BirthOfRama = 1,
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

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDChapterData : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) EPDChapter Chapter = EPDChapter::BirthOfRama;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Objective;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TSoftObjectPtr<UWorld> LevelAsset;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> RequiredBosses;
};
