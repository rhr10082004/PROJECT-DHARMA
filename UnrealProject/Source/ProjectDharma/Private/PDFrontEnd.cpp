#include "PDFrontEnd.h"
#include "PDCampaignSubsystem.h"
#include "PDGameUserSettings.h"
#include "PDSaveGame.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/Texture2D.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/PackageName.h"
#include "Sound/SoundWave.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

TSharedRef<SWidget> UPDFrontEnd::RebuildWidget()
{
    UTexture2D* Art = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Dharma/UI/T_OriginalRamayanaPoster.T_OriginalRamayanaPoster"));
    PosterBrush.SetResourceObject(Art);
    PosterBrush.SetImageSize(FVector2f(1365, 768));
    PosterBrush.DrawAs = ESlateBrushDrawType::Image;
    TSharedRef<SWidget> Root = SNew(SOverlay)
        + SOverlay::Slot()
        [
            SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
            [ SNew(SImage).Image(&PosterBrush).ColorAndOpacity(Art ? FLinearColor::White : FLinearColor::Black) ]
        ]
        + SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(34)
        [
            SNew(SBox).WidthOverride(440)
            [
                SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                .BorderBackgroundColor(FLinearColor(.012f,.018f,.024f,.92f)).Padding(24)
                [ SNew(SScrollBox) + SScrollBox::Slot()[ SAssignNew(Choices,SVerticalBox) ] ]
            ]
        ];
    if (!Art) Feedback = TEXT("Startup poster has not been imported.");
    Show(Page);
    return Root;
}

void UPDFrontEnd::NativeConstruct()
{
    Super::NativeConstruct();
    SetIsFocusable(true);
    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(TakeWidget()));
        PC->bShowMouseCursor = true;
        SetKeyboardFocus();
    }
    if (USoundWave* Theme = LoadObject<USoundWave>(nullptr,TEXT("/Game/Dharma/Audio/SW_SarayuAtDawn.SW_SarayuAtDawn")))
    {
        const auto* Settings = UPDGameUserSettings::GetDharmaUserSettings();
        Score = UGameplayStatics::SpawnSound2D(this, Theme, Settings ? Settings->MasterVolume * Settings->MusicVolume : .65f);
    }
}

void UPDFrontEnd::NativeDestruct()
{
    if (IsValid(Score)) Score->Stop();
    Score = nullptr;
    Super::NativeDestruct();
}

void UPDFrontEnd::ReleaseSlateResources(bool bReleaseChildren)
{
    Super::ReleaseSlateResources(bReleaseChildren);
    Choices.Reset();
}

FReply UPDFrontEnd::NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& Key)
{
    if (Page == EPage::Poster && Key.GetKey() == EKeys::Enter)
    {
        Show(EPage::Menu);
        return FReply::Handled();
    }
    if (Key.GetKey() == EKeys::Escape)
    {
        Show(Page == EPage::Menu ? EPage::Poster : EPage::Menu);
        return FReply::Handled();
    }
    return Super::NativeOnKeyDown(Geometry, Key);
}

void UPDFrontEnd::Label(const FString& Text, int32 Size)
{
    Choices->AddSlot().AutoHeight().Padding(4,6)
    [
        SNew(STextBlock).Text(FText::FromString(Text)).AutoWrapText(true)
        .Font(FCoreStyle::GetDefaultFontStyle("Regular",Size))
        .ColorAndOpacity(FLinearColor(1.f,.78f,.42f))
    ];
}

void UPDFrontEnd::Button(const FString& Text, TFunction<void()> Action, bool bEnabled)
{
    Choices->AddSlot().AutoHeight().Padding(0,3)
    [
        SNew(SButton).Text(FText::FromString(Text)).ContentPadding(FMargin(14,8))
        .IsEnabled(bEnabled).OnClicked_Lambda([Action]()
        {
            // A page transition can remove this button from the tree.
            auto Invoke = Action;
            Invoke();
            return FReply::Handled();
        })
    ];
}

void UPDFrontEnd::Show(EPage NewPage)
{
    Page = NewPage;
    Choices->ClearChildren();
    Label(TEXT("PROJECT DHARMA"), 26);
    Label(TEXT("THE JOURNEY OF RAMA"), 13);
    if (!Feedback.IsEmpty()) { Label(Feedback, 12); Feedback.Reset(); }
    if (Page == EPage::Poster)
    {
        Button(TEXT("ENTER GAME"), [this]{ Show(EPage::Menu); });
        return;
    }
    const FString AutoSlot = TEXT("RamayanaAutoSave");
    if (Page == EPage::Menu)
    {
        Button(TEXT("New Game"), [this]{ Travel(1, FString(), true); });
        Button(TEXT("Continue"), [this,AutoSlot]{ Travel(0, AutoSlot, false); }, HasContinueSave());
        Button(TEXT("Load Game"), [this]{ Show(EPage::Slots); });
        Button(TEXT("Chapter Selection"), [this]{ Show(EPage::Chapters); });
        Button(TEXT("Settings"), [this]{ Show(EPage::Settings); });
        Button(TEXT("Controls"), [this]{ Show(EPage::Controls); });
        Button(TEXT("Credits"), [this]{ Show(EPage::Credits); });
        Button(TEXT("Exit Game"), [this]{ RequestExitGame(); });
        return;
    }
    if (Page == EPage::Slots)
    {
        for (const FString& SaveSlot : TArray<FString>{AutoSlot, TEXT("RamayanaManual")})
        {
            Button(SaveSlot, [this,SaveSlot]{ Travel(0,SaveSlot,false); }, UGameplayStatics::DoesSaveGameExist(SaveSlot,0));
        }
    }
    if (Page == EPage::Chapters)
    {
        const auto* Save = Cast<UPDSaveGame>(UGameplayStatics::LoadGameFromSlot(AutoSlot,0));
        for (const auto& Entry : GetChapterList())
        {
            const int32 Number = Entry.ChapterNumber;
            const bool bUnlocked = Number == 1 || (Save && (Number <= Save->Chapter || Save->UnlockedChapters.Contains(Number)));
            Button(Entry.Title.ToString(), [this,Number,AutoSlot]{ Travel(Number, AutoSlot, false); }, bUnlocked);
        }
    }
    if (Page == EPage::Settings)
    {
        if (auto* Settings = UPDGameUserSettings::GetDharmaUserSettings())
        {
            Button(FString::Printf(TEXT("Mouse sensitivity  %.2f"), Settings->MouseSensitivityX), [this,Settings]{
                Settings->MouseSensitivityX = Settings->MouseSensitivityX >= 2.f ? .5f : Settings->MouseSensitivityX + .25f;
                Settings->MouseSensitivityY = Settings->MouseSensitivityX;
                Settings->SaveSettings();
                Show(EPage::Settings);
            });
            Button(Settings->MusicVolume > 0 ? TEXT("Mute music") : TEXT("Enable music"), [this,Settings]{
                Settings->MusicVolume = Settings->MusicVolume > 0 ? 0.f : .85f;
                if (IsValid(Score)) Score->SetVolumeMultiplier(Settings->MasterVolume * Settings->MusicVolume);
                Settings->SaveSettings();
                Show(EPage::Settings);
            });
            Button(TEXT("High graphics"), [Settings]{ Settings->ApplyQualityPreset(EPDQualityPreset::High); });
            Button(TEXT("Medium graphics"), [Settings]{ Settings->ApplyQualityPreset(EPDQualityPreset::Medium); });
        }
    }
    if (Page == EPage::Controls)
    {
        Label(TEXT("WASD move   Mouse look   Shift sprint   Space jump\nCtrl dodge   Alt guard   C crouch\nLeft mouse attack   Right mouse aim\nMiddle mouse lock   Wheel cycle   R prepare\nE interact   F finisher   1-4 astras   H heal\nTab inventory   K skills   J journal   M map\nEsc pause   Enter confirm"), 14);
    }
    if (Page == EPage::Credits)
    {
        Label(TEXT("Based on the Ramayana. Traditions and tellings vary.\nArtwork supplied by the project owner.\nOriginal score    Sarayu at Dawn"), 14);
    }
    Button(TEXT("Back"), [this]{ Show(EPage::Menu); });
}

void UPDFrontEnd::Travel(int32 Chapter, const FString& SaveSlot, bool bNewGame)
{
    auto* Campaign = GetGameInstance()->GetSubsystem<UPDCampaignSubsystem>();
    if (!Campaign) return;
    UPDSaveGame* Save = SaveSlot.IsEmpty() ? nullptr : Cast<UPDSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlot,0));
    const bool bResume = Chapter == 0;
    if (bResume && !Save)
    {
        Feedback = TEXT("Unable to read that checkpoint.");
        Show(Page);
        return;
    }
    const int32 Target = bResume ? Save->Chapter : Chapter;
    const auto Info = Campaign->GetChapterInfo(Target);
    if (Info.TargetMapPath.IsEmpty() || !FPackageName::DoesPackageExist(Info.TargetMapPath))
    {
        Feedback = FString::Printf(TEXT("Chapter %d is not installed. Your save is unchanged."),Target);
        Show(Page);
        return;
    }
    Campaign->PendingSave = Save;
    Campaign->PendingChapter = Target;
    Campaign->bStartFresh = bNewGame;
    Campaign->bResumeCheckpoint = bResume;
    UGameplayStatics::OpenLevel(this, FName(*Info.TargetMapPath));
}
