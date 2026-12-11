#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PDCombatTypes.h"
#include "PDInventoryComponent.generated.h"

UENUM(BlueprintType)
enum class EPDItemCategory : uint8
{
    Weapon,
    Arrow,
    Ornament,
    Consumable,
    QuestToken,
    UpgradeMaterial
};

USTRUCT(BlueprintType)
struct FPDInventoryItem
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ItemId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EPDItemCategory Category = EPDItemCategory::QuestToken;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Quantity = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bEquipped = false;
};

UCLASS(ClassGroup = (Dharma), meta = (BlueprintSpawnableComponent))
class PROJECTDHARMA_API UPDInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDInventoryComponent();

    UFUNCTION(BlueprintCallable, Category = "Inventory") void AddItem(const FPDInventoryItem& Item);
    UFUNCTION(BlueprintCallable, Category = "Inventory") bool ConsumeItem(FName ItemId, int32 Count = 1);
    UFUNCTION(BlueprintPure, Category = "Inventory") int32 GetItemCount(FName ItemId) const;
    UFUNCTION(BlueprintPure, Category = "Inventory") bool HasItem(FName ItemId) const;
    UFUNCTION(BlueprintCallable, Category = "Inventory") void SeedDefaultQuiver();
    UFUNCTION(BlueprintCallable, Category = "Inventory") int32 GetArrowCount(EPDArrowType ArrowType) const;
    UFUNCTION(BlueprintCallable, Category = "Inventory") bool ConsumeArrow(EPDArrowType ArrowType);
    UFUNCTION(BlueprintCallable, Category = "Inventory") void ReplenishArrows(EPDArrowType ArrowType, int32 Count);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory") TArray<FPDInventoryItem> Items;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory") TMap<EPDArrowType, int32> QuiverArrows;
};
