#include "PDLivingWorldNPC.h"
#include "AIController.h"
#include "Engine/World.h"

APDLivingWorldNPC::APDLivingWorldNPC()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void APDLivingWorldNPC::BeginPlay()
{
    Super::BeginPlay();
}

void APDLivingWorldNPC::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (RoutineWaypoints.IsEmpty() || !GetWorld()) return;

    const float Now = GetWorld()->GetTimeSeconds();
    if (Now < WaitUntilTime) return;

    AAIController* AI = Cast<AAIController>(GetController());
    if (!AI) return;

    const FVector Destination = RoutineWaypoints[WaypointIndex % RoutineWaypoints.Num()];
    if (FVector::DistSquared2D(GetActorLocation(), Destination) <= FMath::Square(90.f))
    {
        WaitUntilTime = Now + WaypointWaitSeconds;
        WaypointIndex = (WaypointIndex + 1) % RoutineWaypoints.Num();
        return;
    }

    AI->MoveToLocation(Destination, 40.f);
}

void APDLivingWorldNPC::TriggerInteraction(AActor* Interactor)
{
    FText Line = FText::FromString(TEXT("May Dharma guide Ayodhya."));
    if (!ContextualLines.IsEmpty())
    {
        Line = ContextualLines[DialogueIndex % ContextualLines.Num()];
        ++DialogueIndex;
    }
    OnNPCInteracted(Interactor, Line);
}
