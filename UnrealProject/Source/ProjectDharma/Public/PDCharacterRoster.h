#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PDCombatTypes.h"
#include "PDCharacterRoster.generated.h"

class UAnimInstance;
class USkeletalMesh;

USTRUCT(BlueprintType)
struct FPDCastMember
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category="Character") EPDCharacterIdentity Identity = EPDCharacterIdentity::Rama;
    UPROPERTY(EditAnywhere, Category="Character") ERamaAppearanceStage Stage = ERamaAppearanceStage::RoyalTraining;
    UPROPERTY(EditAnywhere, Category="Character") bool bAllStages = false;
    UPROPERTY(EditAnywhere, Category="Character") TSoftObjectPtr<USkeletalMesh> Body;
    UPROPERTY(EditAnywhere, Category="Character") TSoftClassPtr<UAnimInstance> Animation;
    UPROPERTY(EditAnywhere, Category="Character") FTransform MeshTransform = FTransform(FRotator(0,-90,0), FVector(0,0,-88));
};

UCLASS(BlueprintType)
class PROJECTDHARMA_API UPDCharacterRoster : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, Category="Characters") TArray<FPDCastMember> Members;

    const FPDCastMember* FindAppearance(EPDCharacterIdentity Identity, ERamaAppearanceStage Stage) const
    {
        const FPDCastMember* Fallback = nullptr;
        for (const auto& Member : Members)
        {
            if (Member.Identity != Identity) continue;
            if (Member.bAllStages) Fallback = &Member;
            else if (Member.Stage == Stage) return &Member;
        }
        return Fallback;
    }
};
