#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PDAstraTypes.h"
#include "PDAstraComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDAstraActivated, FName, AstraId, int32, SlotIndex);

UCLASS(ClassGroup = (Dharma), meta = (BlueprintSpawnableComponent))
class PROJECTDHARMA_API UPDAstraComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDAstraComponent();

    UFUNCTION(BlueprintCallable, Category = "Astras") void InitializeDefaultAstras();
    UFUNCTION(BlueprintCallable, Category = "Astras") bool UnlockAstra(UPDAstraData* AstraData);
    UFUNCTION(BlueprintCallable, Category = "Astras") bool EquipAstraToSlot(FName AstraId, int32 SlotIndex);
    UFUNCTION(BlueprintCallable, Category = "Astras") bool ActivateAstraSlot(int32 SlotIndex, const FVector& SpawnLocation, const FRotator& AimRotation);
    UFUNCTION(BlueprintPure, Category = "Astras") bool CanActivateAstraSlot(int32 SlotIndex) const;
    UFUNCTION(BlueprintPure, Category = "Astras") float GetSlotCooldownRemaining(int32 SlotIndex) const;
    UFUNCTION(BlueprintPure, Category = "Astras") UPDAstraData* GetSlottedAstra(int32 SlotIndex) const;
    UFUNCTION(BlueprintPure, Category = "Astras") TArray<FName> GetUnlockedAstraIds() const;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Astras") TArray<TObjectPtr<UPDAstraData>> UnlockedAstras;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Astras") TArray<TObjectPtr<UPDAstraData>> SlottedAstras;
    UPROPERTY(BlueprintAssignable, Category = "Astras") FPDAstraActivated OnAstraActivated;

private:
    UPROPERTY() TMap<FName, float> CooldownExpiryByAstra;
};
