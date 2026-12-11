#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDCombatTypes.h"
#include "PDChapterTypes.h"
#include "PDUIWidgets.generated.h"

class UTexture2D;

UCLASS(Abstract, Blueprintable)
class PROJECTDHARMA_API UPDStartupWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Startup") FText StudioTitle = FText::FromString(TEXT("PROJECT DHARMA STUDIO"));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Startup") FText GameTitle = FText::FromString(TEXT("PROJECT DHARMA"));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Startup") FText Subtitle = FText::FromString(TEXT("THE JOURNEY OF RAMA"));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Startup") FText ActionLabel = FText::FromString(TEXT("ENTER GAME"));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Startup") FText PromptHint = FText::FromString(TEXT("PRESS ENTER TO BEGIN"));
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Startup") TSoftObjectPtr<UTexture2D> KeyArtPoster;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Startup") bool bPosterReady = false;

    UFUNCTION(BlueprintCallable, Category = "Startup") void TriggerEnterGame();
    UFUNCTION(BlueprintImplementableEvent, Category = "Startup") void OnEnterGameTriggered();

protected:
    virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
    virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
};

UCLASS(Abstract, Blueprintable)
class PROJECTDHARMA_API UPDMainMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Menu") void RequestNewGame();
    UFUNCTION(BlueprintCallable, Category = "Menu") bool RequestContinueGame();
    UFUNCTION(BlueprintCallable, Category = "Menu") bool RequestLoadSlot(const FString& SlotName);
    UFUNCTION(BlueprintCallable, Category = "Menu") bool RequestSelectChapter(int32 ChapterNumber);
    UFUNCTION(BlueprintCallable, Category = "Menu") void RequestExitGame();
    UFUNCTION(BlueprintPure, Category = "Menu") TArray<FPDCampaignChapterSummary> GetChapterList() const;
    UFUNCTION(BlueprintPure, Category = "Menu") bool HasContinueSave() const;
};

UCLASS(Abstract, Blueprintable)
class PROJECTDHARMA_API UPDPlayerHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "HUD") void RefreshFromPlayer();
    UFUNCTION(BlueprintCallable, Category = "HUD") void SetBossStatus(bool bVisible, const FText& BossName, float Health, float MaxHealth);
    UFUNCTION(BlueprintCallable, Category = "HUD") void SetInteractionPrompt(bool bVisible, const FText& PromptText);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") FText CharacterName = FText::FromString(TEXT("RAMA"));
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") float HealthPercent = 1.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") float StaminaPercent = 1.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") float DivineEnergyPercent = 1.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") FText EquippedWeaponName;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") FText CurrentObjectiveText;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") bool bShowAimCrosshair = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD") int32 ArrowCount = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BossHUD") bool bBossBarVisible = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BossHUD") FText ActiveBossName;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BossHUD") float BossHealthPercent = 1.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "InteractHUD") bool bInteractPromptVisible = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "InteractHUD") FText InteractPromptText;
};
