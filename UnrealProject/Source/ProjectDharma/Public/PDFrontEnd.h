#pragma once

#include "CoreMinimal.h"
#include "PDUIWidgets.h"
#include "Styling/SlateBrush.h"
#include "PDFrontEnd.generated.h"

class SVerticalBox;
class UAudioComponent;

UCLASS()
class PROJECTDHARMA_API UPDFrontEnd : public UPDMainMenuWidget
{
    GENERATED_BODY()

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual FReply NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& Key) override;
    virtual void ReleaseSlateResources(bool bReleaseChildren) override;

private:
    enum class EPage : uint8 { Poster, Menu, Slots, Chapters, Settings, Controls, Credits };
    EPage Page = EPage::Poster;
    TSharedPtr<SVerticalBox> Choices;
    UPROPERTY(Transient) FSlateBrush PosterBrush;
    UPROPERTY(Transient) TObjectPtr<UAudioComponent> Score;
    FString Feedback;

    void Show(EPage NewPage);
    void Label(const FString& Text, int32 Size);
    void Button(const FString& Text, TFunction<void()> Action, bool bEnabled = true);
    void Travel(int32 Chapter, const FString& SaveSlot, bool bNewGame);
};
