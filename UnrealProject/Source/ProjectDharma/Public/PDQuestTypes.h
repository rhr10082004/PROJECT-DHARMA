#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDQuestTypes.generated.h"

UENUM(BlueprintType)
enum class EPDQuestState : uint8
{
    Hidden, Available, Active, Completed, Failed
};

USTRUCT(BlueprintType)
struct FPDQuestProgress
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName QuestId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EPDQuestState State = EPDQuestState::Hidden;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 CurrentObjective = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 ObjectiveCount = 0;
};

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDQuestData : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName QuestId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Title;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Description;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> ObjectiveIds;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> PrerequisiteQuestIds;
};
