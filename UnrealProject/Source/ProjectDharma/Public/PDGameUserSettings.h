#pragma once

#include "CoreMinimal.h"
#include "InputCoreTypes.h"
#include "GameFramework/GameUserSettings.h"
#include "PDGameUserSettings.generated.h"

UENUM(BlueprintType)
enum class EPDQualityPreset : uint8
{
    Low,
    Medium,
    High,
    Ultra,
    Cinematic
};

UENUM(BlueprintType)
enum class EPDSubtitleLanguage : uint8
{
    English,
    Hindi
};

UCLASS(Config = GameUserSettings)
class PROJECTDHARMA_API UPDGameUserSettings : public UGameUserSettings
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Settings") static UPDGameUserSettings* GetDharmaUserSettings();
    UFUNCTION(BlueprintCallable, Category = "Settings") void ApplyQualityPreset(EPDQualityPreset Preset);
    UFUNCTION(BlueprintCallable, Category = "Settings") void ApplyAudioAndControlSettings();

    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Graphics") EPDQualityPreset QualityPreset = EPDQualityPreset::High;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Graphics") float FieldOfView = 85.f;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Graphics") bool bEnableMotionBlur = false;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Graphics") bool bEnableTSR = true;

    UPROPERTY(Config) TMap<FName, FKey> DesktopOverrides;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Controls") float MouseSensitivityX = 1.f;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Controls") float MouseSensitivityY = 1.f;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Controls") float AimSensitivity = 0.72f;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Controls") bool bToggleAim = false;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Controls") bool bInvertMouseY = false;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Controls") bool bAimAssistEnabled = true;

    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Audio") float MasterVolume = 1.f;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Audio") float MusicVolume = 0.85f;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Audio") float SFXVolume = 0.9f;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Audio") float DialogueVolume = 1.f;

    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Accessibility") bool bSubtitlesEnabled = true;
    UPROPERTY(Config, EditAnywhere, BlueprintReadWrite, Category = "Accessibility") EPDSubtitleLanguage SubtitleLanguage = EPDSubtitleLanguage::English;
};
