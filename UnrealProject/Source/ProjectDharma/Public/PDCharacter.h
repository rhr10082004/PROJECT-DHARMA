#pragma once

#include "CoreMinimal.h"
#include "InputCoreTypes.h"
#include "GameFramework/Character.h"
#include "PDCombatTypes.h"
#include "PDCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UEnhancedInputLocalPlayerSubsystem;
class UInputMappingContext;
class UInputAction;
class UPDAttributes;
class UPDWeaponData;
class UPDAstraComponent;
class UPDProgressionComponent;
class UPDInventoryComponent;
class APDAICharacter;
class UCameraShakeBase;

UENUM(BlueprintType)
enum class EPDCombatState : uint8
{
    Idle,
    LightAttack,
    HeavyAttack,
    Blocking,
    Dodging,
    Healing,
    NockingArrow,
    Finisher,
    Staggered,
    Dead
};

UCLASS()
class PROJECTDHARMA_API APDCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APDCharacter();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void UnPossessed() override;
    UFUNCTION(BlueprintCallable, Category="Input") bool RemapDesktopKey(FName Binding, FKey NewKey);
    UFUNCTION(BlueprintCallable, Category="Input") void ResetDesktopKeys();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    // Core Combat & Actions
    UFUNCTION(BlueprintCallable, Category = "Combat") void LightAttack();
    UFUNCTION(BlueprintCallable, Category = "Combat") void HeavyAttack();
    UFUNCTION(BlueprintCallable, Category = "Combat") void StartBlocking();
    UFUNCTION(BlueprintCallable, Category = "Combat") void StopBlocking();
    UFUNCTION(BlueprintCallable, Category = "Combat") void Dodge();
    UFUNCTION(BlueprintCallable, Category = "Combat") void ExecuteFinisher();
    UFUNCTION(BlueprintCallable, Category = "Combat") void ActivateSpecialAbility();
    UFUNCTION(BlueprintCallable, Category = "Combat") void InvokeAstraSlot(int32 SlotIndex);
    UFUNCTION(BlueprintCallable, Category = "Combat") void InvokeAstraSlot1() { InvokeAstraSlot(0); }
    UFUNCTION(BlueprintCallable, Category = "Combat") void InvokeAstraSlot2() { InvokeAstraSlot(1); }
    UFUNCTION(BlueprintCallable, Category = "Combat") void InvokeAstraSlot3() { InvokeAstraSlot(2); }
    UFUNCTION(BlueprintCallable, Category = "Combat") void InvokeAstraSlot4() { InvokeAstraSlot(3); }

    // Archery & Weapons
    UFUNCTION(BlueprintCallable, Category = "Archery") void StartAim();
    UFUNCTION(BlueprintCallable, Category = "Archery") void StopAim();
    UFUNCTION(BlueprintCallable, Category = "Archery") void ToggleAim();
    UFUNCTION(BlueprintCallable, Category = "Archery") void NockNextArrow();
    UFUNCTION(BlueprintCallable, Category = "Archery") void CycleArrowType();
    UFUNCTION(BlueprintCallable, Category = "Weapons") void SwitchWeapon(int32 Direction);
    UFUNCTION(BlueprintCallable, Category = "Weapons") void ReloadRangedWeapon() { NockNextArrow(); }

    // Camera & Traversal
    UFUNCTION(BlueprintCallable, Category = "Camera") void SwitchCamera();
    UFUNCTION(BlueprintCallable, Category = "Camera") void SwitchShoulder();
    UFUNCTION(BlueprintCallable, Category = "Camera") void ToggleTargetLock();
    UFUNCTION(BlueprintCallable, Category = "Camera") void SetBossFraming(bool bBossActive);
    UFUNCTION(BlueprintCallable, Category = "Traversal") void ToggleCrouchAction();

    // Damage, Healing, Checkpoints
    UFUNCTION(BlueprintCallable, Category = "Health") void ApplyDamage(float Damage);
    UFUNCTION(BlueprintCallable, Category = "Health") void ApplyDamageFrom(AActor* Source, float Damage);
    UFUNCTION(BlueprintCallable, Category = "Health") void UseHealingCharge();
    UFUNCTION(BlueprintCallable, Category = "Progression") bool RecoverUnbankedCurrency();
    UFUNCTION(BlueprintCallable, Category = "Health") void RespawnAtCheckpoint();
    UFUNCTION(BlueprintCallable, Category = "Identity") void SetPlayableCharacterIdentity(EPDCharacterIdentity NewIdentity, ERamaAppearanceStage Stage);

    // Input Dispatchers
    UFUNCTION(BlueprintCallable, Category = "Input") void PrimaryActionStarted();
    UFUNCTION(BlueprintCallable, Category = "Input") void PrimaryActionReleased();
    UFUNCTION(BlueprintCallable, Category = "Input") void SecondaryActionStarted();
    UFUNCTION(BlueprintCallable, Category = "Input") void SecondaryActionReleased();
    UFUNCTION(BlueprintCallable, Category = "Input") void InteractPressed();

    // Blueprint UI & Narrative Events
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnInteractPressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnAbilityPressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnInventoryPressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnSkillTreePressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnQuestJournalPressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnWorldMapPressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnPausePressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnConfirmPressed();
    UFUNCTION(BlueprintImplementableEvent, Category = "Events") void OnCharacterIdentityChanged(EPDCharacterIdentity Identity, ERamaAppearanceStage Stage);

    // Components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") TObjectPtr<USpringArmComponent> SpringArm;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components") TObjectPtr<UPDAstraComponent> AstraComponent;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components") TObjectPtr<UPDProgressionComponent> ProgressionComponent;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components") TObjectPtr<UPDInventoryComponent> InventoryComponent;

    // Enhanced Input Assets
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputMappingContext> DefaultMapping;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> MoveAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> LookAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> JumpAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> SprintAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> CrouchAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> DodgeAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> LightAttackAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> HeavyAttackAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> BlockAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> SwitchCameraAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> TargetLockAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> AimAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> PrimaryAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> SecondaryAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> TargetCycleAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> WeaponCycleAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> HealAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> NockArrowAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> InteractAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> FinisherAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> AbilityAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> InventoryAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> SkillTreeAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> JournalAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> MapAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") TObjectPtr<UInputAction> PauseAction;

    // Character Identity & Progression
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") EPDCharacterIdentity CharacterIdentity = EPDCharacterIdentity::Rama;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") ERamaAppearanceStage RamaAppearanceStage = ERamaAppearanceStage::RoyalTraining;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Identity") FText CharacterDisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") int32 CurrentStoryChapter = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats") TObjectPtr<UPDAttributes> Attributes;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons") TObjectPtr<UPDWeaponData> EquippedWeapon;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons") TArray<TObjectPtr<UPDWeaponData>> WeaponLoadout;
    UPROPERTY(Transient) TObjectPtr<class UStaticMesh> RoyalArrow;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Archery") EPDArrowType SelectedArrowType = EPDArrowType::Standard;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Archery") bool bArrowNocked = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") int32 HealingCharges = 3;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Archery") int32 RangedAmmo = 40;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Archery") int32 ReserveRangedAmmo = 80;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Archery") int32 MaxRangedAmmo = 40;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") int32 Level = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") int32 UnbankedResolveCurrency = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") int32 RecoverableResolveCurrency = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") bool bHasRecoverableCache = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progression") FVector DeathCacheLocation = FVector::ZeroVector;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat") float ParryWindowStart = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat") float ParryWindowEnd = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat") float DodgeInvulnerabilityEnd = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float Health = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float MaxHealth = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float Stamina = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float MaxStamina = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float DivineEnergy = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float MaxDivineEnergy = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat") EPDCombatState CombatState = EPDCombatState::Idle;

    // Camera & Input Options
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") bool bTargetLocked = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") bool bAiming = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") bool bRightShoulder = true;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") bool bBossFramingActive = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera") float DefaultFOV = 85.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera") float AimFOV = 55.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera") float ExplorationArmLength = 420.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera") float AimArmLength = 205.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera") float BossArmLength = 490.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera") TSubclassOf<UCameraShakeBase> CombatCameraShake;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat") float ChargeStartedAt = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input|Mouse") float MouseSensitivityX = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input|Mouse") float MouseSensitivityY = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input|Mouse") float AimSensitivity = 0.72f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input|Mouse") bool bToggleAim = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input|Mouse") bool bInvertMouseX = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input|Mouse") bool bInvertMouseY = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input|Mouse") bool bAimAssistEnabled = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat") float MeleeTraceRadius = 36.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat") float MeleeTraceDistance = 210.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat") TObjectPtr<APDAICharacter> LockedTarget;

protected:
    UPROPERTY(EditDefaultsOnly, Category="Identity") TObjectPtr<class UPDCharacterRoster> Roster;
    uint32 AppearanceRequest = 0;
    void RefreshAppearance();
    void ConfigureDesktopInput();
    void DetachDesktopInput();
    TWeakObjectPtr<UEnhancedInputLocalPlayerSubsystem> InputOwner;
    UPROPERTY(Transient) TObjectPtr<UInputMappingContext> RuntimeMapping;
    UPROPERTY(Transient) TMap<FName, TObjectPtr<UInputAction>> ExtraActions;
    TMap<FName, FKey> ActiveDesktopKeys;

    void Move(const struct FInputActionValue& Value);
    void Look(const struct FInputActionValue& Value);
    void SprintStarted();
    void SprintStopped();
    void CycleTarget(const struct FInputActionValue& Value);
    void CycleWeaponAction(const struct FInputActionValue& Value);
    void SwitchTarget(int32 Direction);
    void CycleTargetNext();
    void CycleTargetPrevious();
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);

    void UpdateCameraFraming(float DeltaSeconds);
    void PerformMeleeHit(float DamageScale, float PoiseScale);
    void FireRangedAttack(float ChargeAlpha);
    FVector GetAimPoint() const;
    void FindLockTarget();
    void ConsumeBufferedAttack();

    FTimerHandle DodgeTimerHandle;
    FTimerHandle AttackRecoveryTimerHandle;
    FTimerHandle AttackHitFrameTimerHandle;
    FTimerHandle DeathTimerHandle;
    FTransform InitialSpawnTransform;
    FVector LastMoveDirection = FVector::ZeroVector;
    float StaminaRecoveryAllowedAt = 0.f;
    float RiposteWindowEnd = 0.f;
    float ComboResetAt = 0.f;
    int32 LightComboIndex = 0;
    bool bBufferedLightAttack = false;
    bool bBufferedHeavyAttack = false;
    bool bChargeAttackPending = false;
    bool bHanumanEnlarged = false;
    float CurrentAttackChargeAlpha = 0.f;
};
