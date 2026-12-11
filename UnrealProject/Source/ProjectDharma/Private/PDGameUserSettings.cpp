#include "PDGameUserSettings.h"
#include "PDCharacter.h"
#include "PDAudioSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

UPDGameUserSettings* UPDGameUserSettings::GetDharmaUserSettings()
{
    return GEngine ? Cast<UPDGameUserSettings>(GEngine->GetGameUserSettings()) : nullptr;
}

void UPDGameUserSettings::ApplyQualityPreset(EPDQualityPreset Preset)
{
    QualityPreset = Preset;
    int32 Level = 2;
    switch (Preset)
    {
    case EPDQualityPreset::Low: Level = 0; break;
    case EPDQualityPreset::Medium: Level = 1; break;
    case EPDQualityPreset::High: Level = 2; break;
    case EPDQualityPreset::Ultra: Level = 3; break;
    case EPDQualityPreset::Cinematic: Level = 4; break;
    }

    Scalability::FQualityLevels Levels = Scalability::GetQualityLevels();
    Levels.SetFromSingleQualityLevel(Level);
    Levels.ResolutionQuality = Preset == EPDQualityPreset::Low ? 75.f : Preset == EPDQualityPreset::Medium ? 85.f : 100.f;
    Scalability::SetQualityLevels(Levels);
    ApplySettings(false);
}

void UPDGameUserSettings::ApplyAudioAndControlSettings()
{
    FieldOfView = FMath::Clamp(FieldOfView, 65.f, 110.f);
    MouseSensitivityX = FMath::Clamp(MouseSensitivityX, 0.1f, 4.f);
    MouseSensitivityY = FMath::Clamp(MouseSensitivityY, 0.1f, 4.f);
    AimSensitivity = FMath::Clamp(AimSensitivity, 0.1f, 2.f);
    MasterVolume = FMath::Clamp(MasterVolume, 0.f, 1.f);
    MusicVolume = FMath::Clamp(MusicVolume, 0.f, 1.f);
    SFXVolume = FMath::Clamp(SFXVolume, 0.f, 1.f);
    DialogueVolume = FMath::Clamp(DialogueVolume, 0.f, 1.f);

    if (GEngine && GEngine->GetWorldContexts().Num() > 0)
    {
        UWorld* World = GEngine->GetWorldContexts()[0].World();
        if (World)
        {
            if (APDCharacter* Player = Cast<APDCharacter>(UGameplayStatics::GetPlayerPawn(World, 0)))
            {
                Player->DefaultFOV = FieldOfView;
                Player->MouseSensitivityX = MouseSensitivityX;
                Player->MouseSensitivityY = MouseSensitivityY;
                Player->AimSensitivity = AimSensitivity;
                Player->bToggleAim = bToggleAim;
                Player->bInvertMouseY = bInvertMouseY;
                Player->bAimAssistEnabled = bAimAssistEnabled;
            }
            if (UGameInstance* GI = World->GetGameInstance())
            {
                if (UPDAudioSubsystem* Audio = GI->GetSubsystem<UPDAudioSubsystem>())
                {
                    Audio->ApplyVolumes(MasterVolume, MusicVolume, SFXVolume, DialogueVolume);
                }
            }
        }
    }
    SaveSettings();
}
