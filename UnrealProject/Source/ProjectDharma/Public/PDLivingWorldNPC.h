#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PDLivingWorldNPC.generated.h"

UENUM(BlueprintType)
enum class EPDNPCRole : uint8
{
    Citizen,
    Merchant,
    RoyalGuard,
    Sage,
    Royalty,
    Animal
};

UCLASS()
class PROJECTDHARMA_API APDLivingWorldNPC : public ACharacter
{
    GENERATED_BODY()

public:
    APDLivingWorldNPC();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category = "NPC") void TriggerInteraction(AActor* Interactor);
    UFUNCTION(BlueprintImplementableEvent, Category = "NPC") void OnNPCInteracted(AActor* Interactor, const FText& Line);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") FText NPCName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") EPDNPCRole NPCRole = EPDNPCRole::Citizen;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Routine") TArray<FVector> RoutineWaypoints;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Routine") float WaypointWaitSeconds = 3.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue") TArray<FText> ContextualLines;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue") bool bReactsToChapterEvents = true;

private:
    int32 WaypointIndex = 0;
    int32 DialogueIndex = 0;
    float WaitUntilTime = 0.f;
};
