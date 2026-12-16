#include "PDCharacter.h"
#include "PDGameUserSettings.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

void APDCharacter::DetachDesktopInput()
{
    if (InputOwner.IsValid() && DefaultMapping)
    {
        InputOwner->RemoveMappingContext(DefaultMapping);
    }
    InputOwner.Reset();
}

void APDCharacter::UnPossessed()
{
    DetachDesktopInput();
    Super::UnPossessed();
}

void APDCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    DetachDesktopInput();
    Super::EndPlay(EndPlayReason);
}

void APDCharacter::ConfigureDesktopInput()
{
    DetachDesktopInput();
    APlayerController* PC = Cast<APlayerController>(Controller);
    ULocalPlayer* Local = PC ? PC->GetLocalPlayer() : nullptr;
    if (!Local) return;
    InputOwner = Local->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
    if (!InputOwner.IsValid()) return;

    const UPDGameUserSettings* Settings = UPDGameUserSettings::GetDharmaUserSettings();
    if (Settings)
    {
        MouseSensitivityX = Settings->MouseSensitivityX;
        MouseSensitivityY = Settings->MouseSensitivityY;
        AimSensitivity = Settings->AimSensitivity;
        bToggleAim = Settings->bToggleAim;
        bInvertMouseY = Settings->bInvertMouseY;
        bAimAssistEnabled = Settings->bAimAssistEnabled;
        DefaultFOV = Settings->FieldOfView;
    }

    // Respect authored contexts. Only the transient context is owned by this pawn.
    if (!DefaultMapping)
    {
        RuntimeMapping = NewObject<UInputMappingContext>(this);
        DefaultMapping = RuntimeMapping;
    }
    if (DefaultMapping == RuntimeMapping)
    {
        RuntimeMapping->UnmapAll();
        ActiveDesktopKeys.Reset();
        auto Map = [this, Settings](FName Name, TObjectPtr<UInputAction>& Action, FKey Key,
            EInputActionValueType Type = EInputActionValueType::Boolean, bool bY = false, bool bNegative = false)
        {
            if (!Action)
            {
                Action = NewObject<UInputAction>(this);
                Action->ValueType = Type;
                Action->AccumulationBehavior = EInputActionAccumulationBehavior::Cumulative;
            }
            if (Type == EInputActionValueType::Boolean || Action == MoveAction)
            {
                if (Settings)
                {
                    if (const FKey* OverrideKey = Settings->DesktopOverrides.Find(Name))
                    {
                        if (OverrideKey->IsValid()) Key = *OverrideKey;
                    }
                }
                ActiveDesktopKeys.Add(Name, Key);
            }
            FEnhancedActionKeyMapping& Mapping = RuntimeMapping->MapKey(Action.Get(), Key);
            if (bNegative) Mapping.Modifiers.Add(NewObject<UInputModifierNegate>(RuntimeMapping.Get()));
            if (bY) Mapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(RuntimeMapping.Get()));
        };
        const auto Axis = EInputActionValueType::Axis2D;
        Map(TEXT("Forward"), MoveAction, EKeys::W, Axis, true);
        Map(TEXT("Back"), MoveAction, EKeys::S, Axis, true, true);
        Map(TEXT("Left"), MoveAction, EKeys::A, Axis, false, true);
        Map(TEXT("Right"), MoveAction, EKeys::D, Axis);
        Map(TEXT("Yaw"), LookAction, EKeys::MouseX, Axis);
        Map(TEXT("Pitch"), LookAction, EKeys::MouseY, Axis, true, true);
        Map(TEXT("WeaponCycle"), WeaponCycleAction, EKeys::MouseWheelAxis, EInputActionValueType::Axis1D);
        Map(TEXT("Jump"), JumpAction, EKeys::SpaceBar);
        Map(TEXT("Sprint"), SprintAction, EKeys::LeftShift);
        Map(TEXT("Crouch"), CrouchAction, EKeys::C);
        Map(TEXT("Dodge"), DodgeAction, EKeys::LeftControl);
        Map(TEXT("Block"), BlockAction, EKeys::LeftAlt);
        Map(TEXT("Primary"), PrimaryAction, EKeys::LeftMouseButton);
        Map(TEXT("Secondary"), SecondaryAction, EKeys::RightMouseButton);
        Map(TEXT("TargetLock"), TargetLockAction, EKeys::MiddleMouseButton);
        Map(TEXT("CameraSwitch"), SwitchCameraAction, EKeys::V);
        Map(TEXT("Interact"), InteractAction, EKeys::E);
        Map(TEXT("Finisher"), FinisherAction, EKeys::F);
        Map(TEXT("Ability"), AbilityAction, EKeys::Q);
        Map(TEXT("Heal"), HealAction, EKeys::H);
        Map(TEXT("Reload"), NockArrowAction, EKeys::R);
        Map(TEXT("Inventory"), InventoryAction, EKeys::Tab);
        Map(TEXT("SkillTree"), SkillTreeAction, EKeys::K);
        Map(TEXT("QuestJournal"), JournalAction, EKeys::J);
        Map(TEXT("WorldMap"), MapAction, EKeys::M);
        Map(TEXT("Pause"), PauseAction, EKeys::Escape);
        Map(TEXT("Confirm"), ExtraActions.FindOrAdd(TEXT("Confirm")), EKeys::Enter);
        Map(TEXT("Astra1"), ExtraActions.FindOrAdd(TEXT("Astra1")), EKeys::One);
        Map(TEXT("Astra2"), ExtraActions.FindOrAdd(TEXT("Astra2")), EKeys::Two);
        Map(TEXT("Astra3"), ExtraActions.FindOrAdd(TEXT("Astra3")), EKeys::Three);
        Map(TEXT("Astra4"), ExtraActions.FindOrAdd(TEXT("Astra4")), EKeys::Four);
        PauseAction->bTriggerWhenPaused = true;
    }
    InputOwner->AddMappingContext(DefaultMapping, 0);
}

bool APDCharacter::RemapDesktopKey(FName Binding, FKey NewKey)
{
    UPDGameUserSettings* Settings = UPDGameUserSettings::GetDharmaUserSettings();
    if (!Settings || !InputOwner.IsValid() || !ActiveDesktopKeys.Contains(Binding) ||
        !NewKey.IsValid() || NewKey.IsAnalog() || NewKey.IsGamepadKey() || NewKey.IsTouch()) return false;
    for (const auto& Pair : ActiveDesktopKeys)
    {
        if (Pair.Key != Binding && Pair.Value == NewKey) return false;
    }
    Settings->DesktopOverrides.Add(Binding, NewKey);
    Settings->SaveSettings();
    ConfigureDesktopInput();
    return true;
}

void APDCharacter::ResetDesktopKeys()
{
    if (UPDGameUserSettings* Settings = UPDGameUserSettings::GetDharmaUserSettings())
    {
        Settings->DesktopOverrides.Reset();
        Settings->SaveSettings();
        if (InputOwner.IsValid()) ConfigureDesktopInput();
    }
}
