#include "PDWorldSubsystem.h"
#include "GameFramework/Pawn.h"

void UPDWorldSubsystem::RegisterCheckpoint(const FVector& Location, FRotator Rotation)
{
    LatestCheckpointLocation = Location;
    LatestCheckpointRotation = Rotation;
    bCheckpointActive = true;
}

void UPDWorldSubsystem::SetCheckpointActive(bool bActive)
{
    bCheckpointActive = bActive;
}

bool UPDWorldSubsystem::RestoreLatestCheckpoint(APawn* Pawn)
{
    if (!bCheckpointActive || !Pawn) return false;
    Pawn->SetActorLocation(LatestCheckpointLocation);
    Pawn->SetActorRotation(LatestCheckpointRotation);
    return true;
}
