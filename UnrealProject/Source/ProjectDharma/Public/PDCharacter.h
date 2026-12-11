#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PDCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UPDAttributes;
class UPDWeaponData;
class APDAICharacter;

UENUM(BlueprintType)
enum class EPDCombatState : uint8
{
    Idle,
    LightAttack,
    HeavyAttack,
    Blocking,
    Dodging,
    Healing,
    Reloading,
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
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintCallable) void LightAttack();
    UFUNCTION(BlueprintCallable) void HeavyAttack();
    UFUNCTION(BlueprintCallable) void StartBlocking();
    UFUNCTION(BlueprintCallable) void StopBlocking();
    UFUNCTION(BlueprintCallable) void Dodge();
    UFUNCTION(BlueprintCallable) void SwitchCamera();
    UFUNCTION(BlueprintCallable) void ToggleTargetLock();
    UFUNCTION(BlueprintCallable) void ApplyDamage(float Damage);
    UFUNCTION(BlueprintCallable) void ApplyDamageFrom(AActor* Source, float Damage);
    UFUNCTION(BlueprintCallable) void UseHealingCharge();
    UFUNCTION(BlueprintCallable) bool RecoverUnbankedCurrency();
    UFUNCTION(BlueprintCallable) void RespawnAtCheckpoint();
    UFUNCTION(BlueprintCallable) void StartAim();
    UFUNCTION(BlueprintCallable) void StopAim();
    UFUNCTION(BlueprintCallable) void ReloadRangedWeapon();
    UFUNCTION(BlueprintCallable) void SwitchWeapon(int32 Direction);
    UFUNCTION(BlueprintCallable) void PrimaryActionStarted();
    UFUNCTION(BlueprintCallable) void PrimaryActionReleased();
    UFUNCTION(BlueprintCallable) void SecondaryActionStarted();
    UFUNCTION(BlueprintCallable) void SecondaryActionReleased();
    UFUNCTION(BlueprintImplementableEvent) void OnInteractPressed();
    UFUNCTION(BlueprintImplementableEvent) void OnAbilityPressed();
    UFUNCTION(BlueprintImplementableEvent) void OnInventoryPressed();
    UFUNCTION(BlueprintImplementableEvent) void OnPausePressed();
    UFUNCTION(BlueprintCallable) void InteractPressed();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<USpringArmComponent> SpringArm;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputMappingContext> DefaultMapping;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> MoveAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> LookAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> JumpAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> SprintAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> DodgeAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> LightAttackAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> HeavyAttackAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> BlockAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> SwitchCameraAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> TargetLockAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> AimAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> PrimaryAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> SecondaryAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> TargetCycleAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UInputAction> HealAction;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UPDAttributes> Attributes;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<UPDWeaponData> EquippedWeapon;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TArray<TObjectPtr<UPDWeaponData>> WeaponLoadout;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 HealingCharges = 3;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 RangedAmmo = 20;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 ReserveRangedAmmo = 60;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 MaxRangedAmmo = 20;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 Level = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 UnbankedResolveCurrency = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 RecoverableResolveCurrency = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bHasRecoverableCache = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) FVector DeathCacheLocation = FVector::ZeroVector;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float ParryWindowStart = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float ParryWindowEnd = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float DodgeInvulnerabilityEnd = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float Health = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MaxHealth = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float Stamina = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float MaxStamina = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) EPDCombatState CombatState = EPDCombatState::Idle;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bFirstPerson = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bTargetLocked = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bAiming = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float ChargeStartedAt = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input|Mouse") float MouseSensitivityX = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input|Mouse") float MouseSensitivityY = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input|Mouse") float AimSensitivity = .8f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input|Mouse") bool bInvertMouseX = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input|Mouse") bool bInvertMouseY = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat") float MeleeTraceRadius = 34.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat") float MeleeTraceDistance = 210.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") TObjectPtr<APDAICharacter> LockedTarget;

protected:
    void Move(const struct FInputActionValue& Value);
    void Look(const struct FInputActionValue& Value);
    void SprintStarted();
    void SprintStopped();
    void CycleTarget(const struct FInputActionValue& Value);
    void SwitchTarget(int32 Direction);
    void CycleTargetNext();
    void CycleTargetPrevious();
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    FTimerHandle DodgeTimerHandle;
    FTimerHandle AttackRecoveryTimerHandle;
    FTimerHandle AttackHitFrameTimerHandle;
    FTimerHandle DeathTimerHandle;
    FTransform InitialSpawnTransform;
    FVector LastMoveDirection = FVector::ZeroVector;
    float StaminaRecoveryAllowedAt = 0.f;
    bool bChargeAttackPending = false;
    float CurrentAttackChargeAlpha = 0.f;
    void PerformMeleeHit(float DamageScale, float PoiseScale);
    void FireRangedAttack(float ChargeAlpha);
    FVector GetAimPoint() const;
    void FindLockTarget();
};
