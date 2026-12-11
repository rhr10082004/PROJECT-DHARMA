#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PDAudioSubsystem.generated.h"

class UAudioComponent;
class USoundBase;

UENUM(BlueprintType)
enum class EPDMusicTheme : uint8
{
    Title,
    Ayodhya,
    Exploration,
    Forest,
    Rama,
    Sita,
    Hanuman,
    Lanka,
    Boss,
    Ravana,
    Emotional,
    Ending
};

UCLASS()
class PROJECTDHARMA_API UPDAudioSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Audio") void SetMusicTheme(EPDMusicTheme Theme, USoundBase* MusicAsset = nullptr, float FadeDuration = 1.5f);
    UFUNCTION(BlueprintCallable, Category = "Audio") void PlaySpatialSFX(USoundBase* Sound, const FVector& Location, float VolumeScale = 1.f);
    UFUNCTION(BlueprintCallable, Category = "Audio") void ApplyVolumes(float Master, float Music, float SFX, float Dialogue);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio") EPDMusicTheme ActiveTheme = EPDMusicTheme::Title;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio") float MasterVolume = 1.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio") float MusicVolume = 0.85f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio") float SFXVolume = 0.9f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio") float DialogueVolume = 1.f;

private:
    UPROPERTY() TObjectPtr<UAudioComponent> ActiveMusicComponent;
};
