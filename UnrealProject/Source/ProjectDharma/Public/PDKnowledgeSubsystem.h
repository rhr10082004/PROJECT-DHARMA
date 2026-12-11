#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PDKnowledgeSubsystem.generated.h"

UENUM(BlueprintType)
enum class EPDKnowledgeCategory : uint8
{
    Character,
    Creature,
    DivineWeapon,
    Location,
    Event,
    Teaching
};

USTRUCT(BlueprintType)
struct FPDKnowledgeEntry
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName EntryId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Title;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EPDKnowledgeCategory Category = EPDKnowledgeCategory::Character;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Summary;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText TraditionalContext;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bIsTraditionalMaterial = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bUnlocked = false;
};

UCLASS()
class PROJECTDHARMA_API UPDKnowledgeSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UFUNCTION(BlueprintCallable, Category = "Knowledge") void SeedLoreEntries();
    UFUNCTION(BlueprintCallable, Category = "Knowledge") bool UnlockEntry(FName EntryId);
    UFUNCTION(BlueprintPure, Category = "Knowledge") bool IsEntryUnlocked(FName EntryId) const;
    UFUNCTION(BlueprintPure, Category = "Knowledge") TArray<FPDKnowledgeEntry> GetEntriesByCategory(EPDKnowledgeCategory Category) const;
    UFUNCTION(BlueprintPure, Category = "Knowledge") TArray<FName> GetUnlockedEntryIds() const;
    UFUNCTION(BlueprintCallable, Category = "Knowledge") void RestoreUnlockedEntries(const TArray<FName>& EntryIds);

private:
    UPROPERTY() TArray<FPDKnowledgeEntry> Entries;
};
