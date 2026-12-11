#include "PDAudioSubsystem.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

void UPDAudioSubsystem::SetMusicTheme(EPDMusicTheme Theme, USoundBase* MusicAsset, float FadeDuration)
{
    ActiveTheme = Theme;
    if (!MusicAsset || !GetWorld()) return;

    if (ActiveMusicComponent && ActiveMusicComponent->IsPlaying())
    {
        ActiveMusicComponent->FadeOut(FadeDuration, 0.f);
    }

    ActiveMusicComponent = UGameplayStatics::SpawnSound2D(GetWorld(), MusicAsset, MasterVolume * MusicVolume);
    if (ActiveMusicComponent)
    {
        ActiveMusicComponent->FadeIn(FadeDuration, MasterVolume * MusicVolume);
    }
}

void UPDAudioSubsystem::PlaySpatialSFX(USoundBase* Sound, const FVector& Location, float VolumeScale)
{
    if (!Sound || !GetWorld()) return;
    UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sound, Location, MasterVolume * SFXVolume * VolumeScale);
}

void UPDAudioSubsystem::ApplyVolumes(float Master, float Music, float SFX, float Dialogue)
{
    MasterVolume = FMath::Clamp(Master, 0.f, 1.f);
    MusicVolume = FMath::Clamp(Music, 0.f, 1.f);
    SFXVolume = FMath::Clamp(SFX, 0.f, 1.f);
    DialogueVolume = FMath::Clamp(Dialogue, 0.f, 1.f);

    if (ActiveMusicComponent && ActiveMusicComponent->IsPlaying())
    {
        ActiveMusicComponent->SetVolumeMultiplier(MasterVolume * MusicVolume);
    }
}
