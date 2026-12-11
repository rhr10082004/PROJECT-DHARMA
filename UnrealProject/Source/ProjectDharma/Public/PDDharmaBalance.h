#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PDDharmaBalance.generated.h"

UENUM(BlueprintType)
enum class EPDAlignmentPath : uint8
{
    Unresolved,
    Guardian,
    Seeker,
    Renunciant
};

UCLASS()
class PROJECTDHARMA_API UPDDharmaBalance : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable) void RecordDharmaAction(float Weight, const FString& Context);
    UFUNCTION(BlueprintCallable) void RecordAdharmaAction(float Weight, const FString& Context);
    UFUNCTION(BlueprintPure) float GetBalance() const { return Balance; }
    UFUNCTION(BlueprintPure) EPDAlignmentPath GetAlignmentPath() const;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float Balance = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TArray<FString> RecordedConsequences;
};
