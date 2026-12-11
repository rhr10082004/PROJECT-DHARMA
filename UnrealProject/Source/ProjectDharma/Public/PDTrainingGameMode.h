#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "PDGameMode.h"
#include "PDAICharacter.h"
#include "PDTrainingGameMode.generated.h"

UCLASS()
class PROJECTDHARMA_API APDTrainingOpponent : public APDAICharacter
{
    GENERATED_BODY()

public:
    virtual void Tick(float DeltaSeconds) override;
};

UCLASS()
class PROJECTDHARMA_API APDTrainingHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};

UCLASS()
class PROJECTDHARMA_API APDTrainingController : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void SetupInputComponent() override;

private:
    void SavePracticeProgress();
    void LoadPracticeProgress();
};

UCLASS()
class PROJECTDHARMA_API APDTrainingGameMode : public APDGameMode
{
    GENERATED_BODY()

public:
    APDTrainingGameMode();
    virtual void StartPlay() override;
    virtual void RestartPlayer(AController* NewPlayer) override;

    const APDTrainingOpponent* GetOpponent() const { return Opponent.Get(); }

private:
    UPROPERTY()
    TObjectPtr<APDTrainingOpponent> Opponent;
};
