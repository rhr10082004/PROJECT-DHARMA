#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PDCombatTypes.h"
#include "PDProgressionComponent.generated.h"

UENUM(BlueprintType)
enum class EPDSkillBranch : uint8
{
    Archery,
    BladeAndGada,
    DharmaAndResolve,
    TraversalAndPrana
};

USTRUCT(BlueprintType)
struct FPDSkillNode
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName SkillId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Title;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EPDSkillBranch Branch = EPDSkillBranch::Archery;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Cost = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName PrerequisiteSkillId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 RequiredChapter = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bUnlocked = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDLevelUpSignature, int32, NewLevel, int32, SkillPoints);

UCLASS(ClassGroup = (Dharma), meta = (BlueprintSpawnableComponent))
class PROJECTDHARMA_API UPDProgressionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDProgressionComponent();

    UFUNCTION(BlueprintCallable, Category = "Progression") void InitializeSkillTree(EPDCharacterIdentity Identity);
    UFUNCTION(BlueprintCallable, Category = "Progression") void AddExperience(int32 Amount);
    UFUNCTION(BlueprintCallable, Category = "Progression") bool UnlockSkill(FName SkillId, int32 CurrentChapter);
    UFUNCTION(BlueprintPure, Category = "Progression") bool HasSkill(FName SkillId) const;
    UFUNCTION(BlueprintPure, Category = "Progression") int32 GetXpToNextLevel() const;
    UFUNCTION(BlueprintPure, Category = "Progression") TArray<FName> GetUnlockedSkillIds() const;
    UFUNCTION(BlueprintCallable, Category = "Progression") void RestoreUnlockedSkills(const TArray<FName>& SkillIds);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") int32 Level = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") int32 Experience = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") int32 SkillPoints = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") float BowMasteryMultiplier = 1.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") float MeleeMasteryMultiplier = 1.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") float ParryWindowBonusSeconds = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression") TArray<FPDSkillNode> SkillNodes;

    UPROPERTY(BlueprintAssignable, Category = "Progression") FPDLevelUpSignature OnLeveledUp;
};
