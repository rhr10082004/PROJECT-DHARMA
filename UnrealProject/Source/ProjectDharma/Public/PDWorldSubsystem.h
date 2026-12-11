#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PDWorldSubsystem.generated.h"

UCLASS()
class PROJECTDHARMA_API UPDWorldSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable) void RegisterCheckpoint(const FVector& Location, FRotator Rotation);
    UFUNCTION(BlueprintCallable) bool RestoreLatestCheckpoint(APawn* Pawn);
    UFUNCTION(BlueprintCallable) void SetCheckpointActive(bool bActive);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) FVector LatestCheckpointLocation = FVector::ZeroVector;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) FRotator LatestCheckpointRotation = FRotator::ZeroRotator;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bCheckpointActive = false;
};
