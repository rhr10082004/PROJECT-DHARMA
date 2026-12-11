#include "PDInventoryComponent.h"

UPDInventoryComponent::UPDInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SeedDefaultQuiver();
}

void UPDInventoryComponent::SeedDefaultQuiver()
{
    if (QuiverArrows.IsEmpty())
    {
        QuiverArrows.Add(EPDArrowType::Standard, 40);
        QuiverArrows.Add(EPDArrowType::Piercing, 15);
        QuiverArrows.Add(EPDArrowType::Agni, 6);
        QuiverArrows.Add(EPDArrowType::Varuna, 6);
        QuiverArrows.Add(EPDArrowType::Vayu, 6);
        QuiverArrows.Add(EPDArrowType::Celestial, 3);
    }
}

void UPDInventoryComponent::AddItem(const FPDInventoryItem& Item)
{
    if (Item.ItemId.IsNone() || Item.Quantity <= 0) return;
    for (FPDInventoryItem& Existing : Items)
    {
        if (Existing.ItemId == Item.ItemId)
        {
            Existing.Quantity += Item.Quantity;
            return;
        }
    }
    Items.Add(Item);
}

bool UPDInventoryComponent::ConsumeItem(FName ItemId, int32 Count)
{
    if (Count <= 0) return false;
    for (int32 Index = 0; Index < Items.Num(); ++Index)
    {
        if (Items[Index].ItemId == ItemId && Items[Index].Quantity >= Count)
        {
            Items[Index].Quantity -= Count;
            if (Items[Index].Quantity <= 0)
            {
                Items.RemoveAt(Index);
            }
            return true;
        }
    }
    return false;
}

int32 UPDInventoryComponent::GetItemCount(FName ItemId) const
{
    for (const FPDInventoryItem& Entry : Items)
    {
        if (Entry.ItemId == ItemId) return Entry.Quantity;
    }
    return 0;
}

bool UPDInventoryComponent::HasItem(FName ItemId) const
{
    return GetItemCount(ItemId) > 0;
}

int32 UPDInventoryComponent::GetArrowCount(EPDArrowType ArrowType) const
{
    const int32* Found = QuiverArrows.Find(ArrowType);
    return Found ? *Found : 0;
}

bool UPDInventoryComponent::ConsumeArrow(EPDArrowType ArrowType)
{
    int32* Found = QuiverArrows.Find(ArrowType);
    if (!Found || *Found <= 0) return false;
    --(*Found);
    return true;
}

void UPDInventoryComponent::ReplenishArrows(EPDArrowType ArrowType, int32 Count)
{
    if (Count <= 0) return;
    int32& Current = QuiverArrows.FindOrAdd(ArrowType);
    Current = FMath::Clamp(Current + Count, 0, 99);
}
