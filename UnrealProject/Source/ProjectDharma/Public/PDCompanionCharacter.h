#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PDCombatTypes.h"
#include "PDCompanionCharacter.generated.h"

UENUM(BlueprintType)
enum class EPDCompanionStance : uint8
{
    Follow,
    AssistCombat,
    DefendPlayer,
    HoldPosition,
    NarrativeLead
};

UCLASS()
class PROJECTDHARMA_API APDCompanionCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APDCompanionCharacter();
    virtual void BeginPlay() override;
    UPROPERTY(EditAnywhere, Category="Identity") ERamaAppearanceStage AppearanceStage = ERamaAppearanceStage::RoyalTraining;
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category = "Companion") void SetCompanionStance(EPDCompanionStance NewStance);
    UFUNCTION(BlueprintCallable, Category = "Companion") void SpeakContextualLine(const FText& Line);
    UFUNCTION(BlueprintImplementableEvent, Category = "Companion") void OnCompanionLineSpoken(const FText& Line);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") EPDCharacterIdentity CompanionIdentity = EPDCharacterIdentity::Lakshmana;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Companion") EPDCompanionStance Stance = EPDCompanionStance::AssistCombat;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Companion") float FollowDistance = 260.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Companion") float PlayerClearanceRadius = 115.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Companion") float AssistDamage = 22.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Companion") float AssistCooldown = 1.8f;

private:
    float NextAssistTime = 0.f;
};
