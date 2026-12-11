#include "PDCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "PDAttributes.h"
#include "PDWeaponData.h"
#include "PDProjectile.h"
#include "PDAICharacter.h"
#include "PDWorldSubsystem.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
#include "CollisionShape.h"
#include "Animation/AnimInstance.h"
#include "InputActionValue.h"

APDCharacter::APDCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 420.f;
    SpringArm->bUsePawnControlRotation = true;
    SpringArm->bEnableCameraLag = true;
    SpringArm->CameraLagSpeed = 12.f;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(SpringArm);
    FollowCamera->bUsePawnControlRotation = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 520.f;

    UPDWeaponData* Sunsteel = CreateDefaultSubobject<UPDWeaponData>(TEXT("StarterSunsteel"));
    Sunsteel->WeaponId = TEXT("sunsteel");
    Sunsteel->DisplayName = FText::FromString(TEXT("Training Sword"));
    Sunsteel->WeaponClass = EPDWeaponClass::Sword;
    Sunsteel->BaseDamage = 28.f;
    Sunsteel->Reach = 185.f;
    Sunsteel->StaminaCostLight = 12.f;
    Sunsteel->StaminaCostHeavy = 24.f;
    WeaponLoadout.Add(Sunsteel);

    UPDWeaponData* AshBow = CreateDefaultSubobject<UPDWeaponData>(TEXT("StarterAshBow"));
    AshBow->WeaponId = TEXT("ash_bow");
    AshBow->DisplayName = FText::FromString(TEXT("Training Bow"));
    AshBow->WeaponClass = EPDWeaponClass::Bow;
    AshBow->BaseDamage = 36.f;
    AshBow->bSupportsAim = true;
    AshBow->bSupportsCharge = true;
    AshBow->StaminaCostLight = 8.f;
    AshBow->ProjectileClass = APDProjectile::StaticClass();
    WeaponLoadout.Add(AshBow);
    EquippedWeapon = AshBow;
}

void APDCharacter::BeginPlay()
{
    Super::BeginPlay();
    InitialSpawnTransform = GetActorTransform();
    if (Attributes)
    {
        MaxHealth = Attributes->GetMaxHealth();
        Health = MaxHealth;
        MaxStamina = Attributes->GetMaxStamina();
        Stamina = MaxStamina;
    }

    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
                LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (DefaultMapping)
                    InputSubsystem->AddMappingContext(DefaultMapping, 0);
            }
        }
    }
}

void APDCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (CombatState == EPDCombatState::Dead) return;
    if (GetCharacterMovement()->MaxWalkSpeed > 520.f && GetVelocity().SizeSquared2D() > 10.f)
    {
        Stamina = FMath::Max(0.f, Stamina - 18.f * DeltaSeconds);
        if (Stamina <= 0.f) SprintStopped();
    }
    else if (Stamina < MaxStamina && CombatState != EPDCombatState::Dodging &&
        GetWorld()->GetTimeSeconds() >= StaminaRecoveryAllowedAt)
    {
        Stamina = FMath::Min(MaxStamina, Stamina + 22.f * DeltaSeconds);
    }

    if (bTargetLocked && IsValid(LockedTarget) && LockedTarget->EnemyHealth > 0.f && FVector::DistSquared(GetActorLocation(), LockedTarget->GetActorLocation()) < FMath::Square(3500.f) && Controller)
    {
        const FVector AimDirection = LockedTarget->GetActorLocation() - FollowCamera->GetComponentLocation();
        const FRotator Desired = AimDirection.Rotation();
        Controller->SetControlRotation(FMath::RInterpTo(Controller->GetControlRotation(), Desired, DeltaSeconds, 5.f));
    }
    else if (bTargetLocked)
    {
        bTargetLocked = false;
        LockedTarget = nullptr;
    }
}

void APDCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    if (!DefaultMapping)
    {
        PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &APDCharacter::MoveForward);
        PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &APDCharacter::MoveRight);
        PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APDCharacter::Turn);
        PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APDCharacter::LookUp);
        PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
        PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
        PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &APDCharacter::SprintStarted);
        PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &APDCharacter::SprintStopped);
        PlayerInputComponent->BindAction(TEXT("Dodge"), IE_Pressed, this, &APDCharacter::Dodge);
        PlayerInputComponent->BindAction(TEXT("Primary"), IE_Pressed, this, &APDCharacter::PrimaryActionStarted);
        PlayerInputComponent->BindAction(TEXT("Primary"), IE_Released, this, &APDCharacter::PrimaryActionReleased);
        PlayerInputComponent->BindAction(TEXT("Secondary"), IE_Pressed, this, &APDCharacter::SecondaryActionStarted);
        PlayerInputComponent->BindAction(TEXT("Secondary"), IE_Released, this, &APDCharacter::SecondaryActionReleased);
        PlayerInputComponent->BindAction(TEXT("TargetLock"), IE_Pressed, this, &APDCharacter::ToggleTargetLock);
        PlayerInputComponent->BindAction(TEXT("TargetNext"), IE_Pressed, this, &APDCharacter::CycleTargetNext);
        PlayerInputComponent->BindAction(TEXT("TargetPrevious"), IE_Pressed, this, &APDCharacter::CycleTargetPrevious);
        PlayerInputComponent->BindAction(TEXT("CameraSwitch"), IE_Pressed, this, &APDCharacter::SwitchCamera);
        PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &APDCharacter::InteractPressed);
        PlayerInputComponent->BindAction(TEXT("Ability"), IE_Pressed, this, &APDCharacter::OnAbilityPressed);
        PlayerInputComponent->BindAction(TEXT("Heal"), IE_Pressed, this, &APDCharacter::UseHealingCharge);
        PlayerInputComponent->BindAction(TEXT("Reload"), IE_Pressed, this, &APDCharacter::ReloadRangedWeapon);
        PlayerInputComponent->BindAction(TEXT("Inventory"), IE_Pressed, this, &APDCharacter::OnInventoryPressed);
        PlayerInputComponent->BindAction(TEXT("Pause"), IE_Pressed, this, &APDCharacter::OnPausePressed);
    }

    if (UEnhancedInputComponent* Enhanced = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction) Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APDCharacter::Move);
        if (LookAction) Enhanced->BindAction(LookAction, ETriggerEvent::Triggered, this, &APDCharacter::Look);
        if (JumpAction) Enhanced->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
        if (SprintAction) Enhanced->BindAction(SprintAction, ETriggerEvent::Started, this, &APDCharacter::SprintStarted);
        if (SprintAction) Enhanced->BindAction(SprintAction, ETriggerEvent::Completed, this, &APDCharacter::SprintStopped);
        if (DodgeAction) Enhanced->BindAction(DodgeAction, ETriggerEvent::Started, this, &APDCharacter::Dodge);
        if (LightAttackAction) Enhanced->BindAction(LightAttackAction, ETriggerEvent::Started, this, &APDCharacter::LightAttack);
        if (HeavyAttackAction) Enhanced->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &APDCharacter::HeavyAttack);
        if (BlockAction) Enhanced->BindAction(BlockAction, ETriggerEvent::Started, this, &APDCharacter::StartBlocking);
        if (BlockAction) Enhanced->BindAction(BlockAction, ETriggerEvent::Completed, this, &APDCharacter::StopBlocking);
        if (SwitchCameraAction) Enhanced->BindAction(SwitchCameraAction, ETriggerEvent::Started, this, &APDCharacter::SwitchCamera);
        if (TargetLockAction) Enhanced->BindAction(TargetLockAction, ETriggerEvent::Started, this, &APDCharacter::ToggleTargetLock);
        if (AimAction) Enhanced->BindAction(AimAction, ETriggerEvent::Started, this, &APDCharacter::StartAim);
        if (AimAction) Enhanced->BindAction(AimAction, ETriggerEvent::Completed, this, &APDCharacter::StopAim);
        if (PrimaryAction) Enhanced->BindAction(PrimaryAction, ETriggerEvent::Started, this, &APDCharacter::PrimaryActionStarted);
        if (PrimaryAction) Enhanced->BindAction(PrimaryAction, ETriggerEvent::Completed, this, &APDCharacter::PrimaryActionReleased);
        if (SecondaryAction) Enhanced->BindAction(SecondaryAction, ETriggerEvent::Started, this, &APDCharacter::SecondaryActionStarted);
        if (SecondaryAction) Enhanced->BindAction(SecondaryAction, ETriggerEvent::Completed, this, &APDCharacter::SecondaryActionReleased);
        if (TargetCycleAction) Enhanced->BindAction(TargetCycleAction, ETriggerEvent::Triggered, this, &APDCharacter::CycleTarget);
        if (HealAction) Enhanced->BindAction(HealAction, ETriggerEvent::Started, this, &APDCharacter::UseHealingCharge);
    }
}

void APDCharacter::Move(const FInputActionValue& Value)
{
    if (CombatState != EPDCombatState::Idle && CombatState != EPDCombatState::Blocking) return;
    const FVector2D Axis = Value.Get<FVector2D>();
    const FRotator Control = Controller ? Controller->GetControlRotation() : FRotator::ZeroRotator;
    const FRotator Yaw(0.f, Control.Yaw, 0.f);
    AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Axis.Y);
    AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Axis.X);
    LastMoveDirection = (FRotationMatrix(Yaw).GetUnitAxis(EAxis::X) * Axis.Y +
        FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y) * Axis.X).GetSafeNormal();
}

void APDCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    if (Controller)
    {
        const float Sensitivity = bAiming ? AimSensitivity : 1.f;
        AddControllerYawInput(Axis.X * MouseSensitivityX * Sensitivity * (bInvertMouseX ? -1.f : 1.f));
        AddControllerPitchInput(Axis.Y * MouseSensitivityY * Sensitivity * (bInvertMouseY ? -1.f : 1.f));
    }
}

void APDCharacter::MoveForward(float Value)
{
    if (Value == 0.f || (CombatState != EPDCombatState::Idle && CombatState != EPDCombatState::Blocking)) return;
    const FRotator Yaw(0.f, Controller ? Controller->GetControlRotation().Yaw : GetActorRotation().Yaw, 0.f);
    const FVector Direction = FRotationMatrix(Yaw).GetUnitAxis(EAxis::X);
    AddMovementInput(Direction, Value);
    LastMoveDirection = (LastMoveDirection + Direction * Value).GetClampedToMaxSize(1.f);
}

void APDCharacter::MoveRight(float Value)
{
    if (Value == 0.f || (CombatState != EPDCombatState::Idle && CombatState != EPDCombatState::Blocking)) return;
    const FRotator Yaw(0.f, Controller ? Controller->GetControlRotation().Yaw : GetActorRotation().Yaw, 0.f);
    const FVector Direction = FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y);
    AddMovementInput(Direction, Value);
    LastMoveDirection = (LastMoveDirection + Direction * Value).GetClampedToMaxSize(1.f);
}

void APDCharacter::Turn(float Value) { AddControllerYawInput(Value * MouseSensitivityX * (bAiming ? AimSensitivity : 1.f) * (bInvertMouseX ? -1.f : 1.f)); }
void APDCharacter::LookUp(float Value) { AddControllerPitchInput(Value * MouseSensitivityY * (bAiming ? AimSensitivity : 1.f) * (bInvertMouseY ? -1.f : 1.f)); }
void APDCharacter::SprintStarted()
{
    if (Stamina >= 10.f && CombatState == EPDCombatState::Idle)
        GetCharacterMovement()->MaxWalkSpeed = 760.f;
}
void APDCharacter::SprintStopped()
{
    GetCharacterMovement()->MaxWalkSpeed = 520.f;
    StaminaRecoveryAllowedAt = GetWorld() ? GetWorld()->GetTimeSeconds() + .75f : 0.f;
}

void APDCharacter::LightAttack()
{
    const float Cost = EquippedWeapon ? EquippedWeapon->StaminaCostLight : 12.f;
    if (Stamina < Cost || CombatState != EPDCombatState::Idle) return;
    Stamina -= Cost;
    StaminaRecoveryAllowedAt = GetWorld()->GetTimeSeconds() + .9f;
    CombatState = EPDCombatState::LightAttack;
    if (EquippedWeapon && !EquippedWeapon->LightMontage.IsNull() && GetMesh() && GetMesh()->GetAnimInstance())
        GetMesh()->GetAnimInstance()->Montage_Play(EquippedWeapon->LightMontage.LoadSynchronous());
    GetWorldTimerManager().SetTimer(AttackHitFrameTimerHandle, [this]() { PerformMeleeHit(1.f, 1.f); }, .16f, false);
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState == EPDCombatState::LightAttack) CombatState = EPDCombatState::Idle;
    }, EquippedWeapon ? .62f / FMath::Max(0.1f, EquippedWeapon->AttackSpeed) : .62f, false);
}

void APDCharacter::HeavyAttack()
{
    const float Cost = EquippedWeapon ? EquippedWeapon->StaminaCostHeavy : 24.f;
    if (Stamina < Cost || CombatState != EPDCombatState::Idle) return;
    Stamina -= Cost;
    StaminaRecoveryAllowedAt = GetWorld()->GetTimeSeconds() + 1.15f;
    CombatState = EPDCombatState::HeavyAttack;
    if (EquippedWeapon && !EquippedWeapon->HeavyMontage.IsNull() && GetMesh() && GetMesh()->GetAnimInstance())
        GetMesh()->GetAnimInstance()->Montage_Play(EquippedWeapon->HeavyMontage.LoadSynchronous());
    GetWorldTimerManager().SetTimer(AttackHitFrameTimerHandle, [this]() {
        PerformMeleeHit(1.45f + CurrentAttackChargeAlpha * .9f, 1.8f + CurrentAttackChargeAlpha);
        CurrentAttackChargeAlpha = 0.f;
    }, .34f, false);
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState == EPDCombatState::HeavyAttack) CombatState = EPDCombatState::Idle;
    }, EquippedWeapon ? 1.1f / FMath::Max(0.1f, EquippedWeapon->AttackSpeed) : 1.1f, false);
}

void APDCharacter::StartBlocking()
{
    if (CombatState != EPDCombatState::Idle) return;
    CombatState = EPDCombatState::Blocking;
    const float Now = GetWorld()->GetTimeSeconds();
    ParryWindowStart = Now;
    ParryWindowEnd = Now + .22f;
}
void APDCharacter::StopBlocking() { if (CombatState == EPDCombatState::Blocking) CombatState = EPDCombatState::Idle; }

void APDCharacter::Dodge()
{
    if (Stamina < 20.f || CombatState != EPDCombatState::Idle) return;
    Stamina -= 20.f;
    StaminaRecoveryAllowedAt = GetWorld()->GetTimeSeconds() + .85f;
    CombatState = EPDCombatState::Dodging;
    DodgeInvulnerabilityEnd = GetWorld()->GetTimeSeconds() + .38f;
    const FVector DodgeDirection = LastMoveDirection.IsNearlyZero() ? GetActorForwardVector() : LastMoveDirection;
    LaunchCharacter(DodgeDirection * 650.f + FVector::UpVector * 90.f, true, true);
    GetWorldTimerManager().SetTimer(DodgeTimerHandle, [this]() { CombatState = EPDCombatState::Idle; }, .55f, false);
}

void APDCharacter::SwitchCamera()
{
    bFirstPerson = !bFirstPerson;
    SpringArm->bEnableCameraLag = !bFirstPerson;
    SpringArm->TargetArmLength = bFirstPerson ? 8.f : 420.f;
    FollowCamera->SetRelativeLocation(bFirstPerson ? FVector(0.f, 0.f, 64.f) : FVector::ZeroVector);
    if (GetMesh())
        GetMesh()->SetOwnerNoSee(bFirstPerson);
}

void APDCharacter::ToggleTargetLock()
{
    if (bTargetLocked)
    {
        bTargetLocked = false;
        LockedTarget = nullptr;
        return;
    }
    FindLockTarget();
}

void APDCharacter::ApplyDamage(float Damage)
{
    ApplyDamageFrom(nullptr, Damage);
}

void APDCharacter::ApplyDamageFrom(AActor* Source, float Damage)
{
    if (!GetWorld()) return;
    if (CombatState == EPDCombatState::Dead || !FMath::IsFinite(Damage) || Damage <= 0.f) return;
    const float Now = GetWorld()->GetTimeSeconds();
    if (Now <= DodgeInvulnerabilityEnd)
        return;
    if (CombatState == EPDCombatState::Blocking)
    {
        if (Now >= ParryWindowStart && Now <= ParryWindowEnd)
        {
            if (APDAICharacter* Attacker = Cast<APDAICharacter>(Source))
                Attacker->SetAIState(EPDAIState::Stagger);
            CombatState = EPDCombatState::Idle;
            return;
        }
        Damage *= .25f;
        Stamina = FMath::Max(0.f, Stamina - Damage * 1.5f);
        if (Stamina <= 0.f)
            Damage *= 2.f;
    }
    GetWorldTimerManager().ClearTimer(AttackHitFrameTimerHandle);
    GetWorldTimerManager().ClearTimer(DodgeTimerHandle);
    bChargeAttackPending = false;
    CurrentAttackChargeAlpha = 0.f;
    StopAim();
    SprintStopped();
    Health = FMath::Max(0.f, Health - Damage);
    if (Health <= 0.f)
    {
        CombatState = EPDCombatState::Dead;
        GetCharacterMovement()->DisableMovement();
        if (bHasRecoverableCache)
        {
            RecoverableResolveCurrency = 0;
            bHasRecoverableCache = false;
        }
        if (UnbankedResolveCurrency > 0)
        {
            RecoverableResolveCurrency = UnbankedResolveCurrency;
            UnbankedResolveCurrency = 0;
            DeathCacheLocation = GetActorLocation();
            bHasRecoverableCache = true;
        }
        GetWorldTimerManager().SetTimer(DeathTimerHandle, this, &APDCharacter::RespawnAtCheckpoint, 2.f, false);
    }
    else
    {
        CombatState = EPDCombatState::Staggered;
        GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
            if (CombatState == EPDCombatState::Staggered) CombatState = EPDCombatState::Idle;
        }, .42f, false);
    }
}

void APDCharacter::UseHealingCharge()
{
    if (HealingCharges <= 0 || Health >= MaxHealth || CombatState != EPDCombatState::Idle)
        return;
    HealingCharges--;
    CombatState = EPDCombatState::Healing;
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState != EPDCombatState::Healing) return;
        Health = FMath::Min(MaxHealth, Health + MaxHealth * .45f);
        CombatState = EPDCombatState::Idle;
    }, 1.f, false);
}

bool APDCharacter::RecoverUnbankedCurrency()
{
    if (!bHasRecoverableCache || RecoverableResolveCurrency <= 0 ||
        FVector::DistSquared(GetActorLocation(), DeathCacheLocation) > FMath::Square(240.f))
        return false;
    UnbankedResolveCurrency += RecoverableResolveCurrency;
    RecoverableResolveCurrency = 0;
    bHasRecoverableCache = false;
    return true;
}

void APDCharacter::InteractPressed()
{
    if (CombatState != EPDCombatState::Idle) return;
    if (RecoverUnbankedCurrency())
        return;
    OnInteractPressed();
}

void APDCharacter::RespawnAtCheckpoint()
{
    if (CombatState != EPDCombatState::Dead || !GetWorld()) return;
    bool bRestored = false;
    if (UPDWorldSubsystem* WorldState = GetWorld()->GetSubsystem<UPDWorldSubsystem>())
        bRestored = WorldState->RestoreLatestCheckpoint(this);
    if (!bRestored)
        SetActorTransform(InitialSpawnTransform);
    Health = MaxHealth;
    Stamina = MaxStamina;
    HealingCharges = 3;
    StopAim();
    SprintStopped();
    bChargeAttackPending = false;
    CurrentAttackChargeAlpha = 0.f;
    bTargetLocked = false;
    LockedTarget = nullptr;
    CombatState = EPDCombatState::Idle;
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    SetActorEnableCollision(true);
}

void APDCharacter::StartAim()
{
    if (!EquippedWeapon || !EquippedWeapon->bSupportsAim || CombatState != EPDCombatState::Idle)
        return;
    bAiming = true;
    SpringArm->TargetArmLength = bFirstPerson ? 8.f : 250.f;
    FollowCamera->SetFieldOfView(55.f);
}

void APDCharacter::StopAim()
{
    if (!bAiming) return;
    bAiming = false;
    SpringArm->TargetArmLength = bFirstPerson ? 8.f : 420.f;
    FollowCamera->SetFieldOfView(90.f);
}

void APDCharacter::ReloadRangedWeapon()
{
    if (!EquippedWeapon || EquippedWeapon->WeaponClass != EPDWeaponClass::Bow ||
        CombatState != EPDCombatState::Idle || RangedAmmo >= MaxRangedAmmo || ReserveRangedAmmo <= 0)
        return;
    CombatState = EPDCombatState::Reloading;
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState != EPDCombatState::Reloading) return;
        const int32 Needed = MaxRangedAmmo - RangedAmmo;
        const int32 Loaded = FMath::Min(Needed, ReserveRangedAmmo);
        RangedAmmo += Loaded;
        ReserveRangedAmmo -= Loaded;
        CombatState = EPDCombatState::Idle;
    }, .9f, false);
}

void APDCharacter::PrimaryActionStarted()
{
    if (CombatState != EPDCombatState::Idle || !EquippedWeapon) return;
    if (EquippedWeapon->WeaponClass == EPDWeaponClass::Bow)
    {
        bChargeAttackPending = EquippedWeapon->bSupportsCharge;
        ChargeStartedAt = GetWorld()->GetTimeSeconds();
        if (!bChargeAttackPending) FireRangedAttack(0.f);
        return;
    }
    if (EquippedWeapon->WeaponClass == EPDWeaponClass::MythicWeapon)
    {
        ChargeStartedAt = GetWorld()->GetTimeSeconds();
        bChargeAttackPending = EquippedWeapon->bSupportsCharge;
        if (!bChargeAttackPending) LightAttack();
        return;
    }
    LightAttack();
}

void APDCharacter::PrimaryActionReleased()
{
    if (!bChargeAttackPending || !EquippedWeapon) return;
    const float Elapsed = FMath::Max(0.f, GetWorld()->GetTimeSeconds() - ChargeStartedAt);
    const float Alpha = FMath::Clamp(Elapsed / FMath::Max(.1f, EquippedWeapon->MaxChargeSeconds), 0.f, 1.f);
    bChargeAttackPending = false;
    if (EquippedWeapon->WeaponClass == EPDWeaponClass::Bow)
        FireRangedAttack(Alpha);
    else if (CombatState == EPDCombatState::Idle)
    {
        CurrentAttackChargeAlpha = EquippedWeapon->bSupportsCharge ? Alpha : 0.f;
        HeavyAttack();
    }
}

void APDCharacter::SecondaryActionStarted()
{
    if (!EquippedWeapon || CombatState != EPDCombatState::Idle) return;
    if (EquippedWeapon->bSupportsAim)
    {
        StartAim();
        return;
    }
    ChargeStartedAt = GetWorld()->GetTimeSeconds();
    bChargeAttackPending = EquippedWeapon->bSupportsCharge;
    if (!bChargeAttackPending) HeavyAttack();
}

void APDCharacter::SecondaryActionReleased()
{
    if (bAiming)
    {
        StopAim();
        return;
    }
    if (!bChargeAttackPending || !EquippedWeapon) return;
    const float Elapsed = FMath::Max(0.f, GetWorld()->GetTimeSeconds() - ChargeStartedAt);
    bChargeAttackPending = false;
    if (Elapsed >= .2f && CombatState == EPDCombatState::Idle) {
        CurrentAttackChargeAlpha = FMath::Clamp(Elapsed / FMath::Max(.1f, EquippedWeapon->MaxChargeSeconds), 0.f, 1.f);
        HeavyAttack();
    }
}

FVector APDCharacter::GetAimPoint() const
{
    if (bTargetLocked && IsValid(LockedTarget))
        return LockedTarget->GetActorLocation() + FVector(0.f, 0.f, 70.f);
    if (!FollowCamera || !GetWorld()) return GetActorLocation() + GetActorForwardVector() * 10000.f;
    const FVector Origin = FollowCamera->GetComponentLocation();
    const FVector Direction = FollowCamera->GetForwardVector();
    const FVector End = Origin + Direction * 12000.f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(PlayerAiming), true, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Origin, End, ECC_Visibility, Params))
        return Hit.ImpactPoint;
    return End;
}

void APDCharacter::FireRangedAttack(float ChargeAlpha)
{
    if (!EquippedWeapon || EquippedWeapon->WeaponClass != EPDWeaponClass::Bow ||
        CombatState != EPDCombatState::Idle || RangedAmmo <= 0 || Stamina < EquippedWeapon->StaminaCostLight)
        return;

    --RangedAmmo;
    Stamina -= EquippedWeapon->StaminaCostLight;
    StaminaRecoveryAllowedAt = GetWorld()->GetTimeSeconds() + .8f;
    CombatState = EPDCombatState::LightAttack;
    const FVector AimPoint = GetAimPoint();
    const FName WeaponSocket(TEXT("WeaponSocket"));
    const FVector SpawnLocation = GetMesh() && GetMesh()->DoesSocketExist(WeaponSocket)
        ? GetMesh()->GetSocketLocation(WeaponSocket)
        : GetActorLocation() + GetBaseAimRotation().Vector() * 75.f + FVector(0.f, 0.f, 50.f);
    const FRotator AimRotation = (AimPoint - SpawnLocation).Rotation();
    if (EquippedWeapon->ProjectileClass)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        SpawnParams.Instigator = this;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        const float Damage = EquippedWeapon->BaseDamage * (1.f + FMath::Clamp(ChargeAlpha, 0.f, 1.f) * .75f);
        if (APDProjectile* Projectile = GetWorld()->SpawnActor<APDProjectile>(
            EquippedWeapon->ProjectileClass, SpawnLocation, AimRotation, SpawnParams))
        {
            Projectile->InitializeProjectile(this, Damage, 2800.f + ChargeAlpha * 900.f);
        }
    }
    else
    {
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(RangedAttack), true, this);
        const FVector End = SpawnLocation + AimRotation.Vector() * 12000.f;
        if (GetWorld()->LineTraceSingleByChannel(Hit, SpawnLocation, End, ECC_Visibility, Params))
            if (APDAICharacter* Enemy = Cast<APDAICharacter>(Hit.GetActor()))
                Enemy->ApplyEnemyDamage(EquippedWeapon->BaseDamage * (1.f + ChargeAlpha * .75f));
    }
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState == EPDCombatState::LightAttack) CombatState = EPDCombatState::Idle;
    }, .42f, false);
}

void APDCharacter::PerformMeleeHit(float DamageScale, float PoiseScale)
{
    if (!GetWorld() || (CombatState != EPDCombatState::LightAttack && CombatState != EPDCombatState::HeavyAttack)) return;
    const float BaseDamage = EquippedWeapon ? EquippedWeapon->BaseDamage : 24.f;
    const float Reach = EquippedWeapon ? EquippedWeapon->Reach : MeleeTraceDistance;
    const FVector AttackDirection = bTargetLocked && IsValid(LockedTarget) ?
        (LockedTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal() : GetActorForwardVector();
    const FVector Start = GetActorLocation() + FVector(0.f, 0.f, 45.f) + AttackDirection * 35.f;
    const FVector End = Start + AttackDirection * Reach;
    TArray<FHitResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(MeleeAttack), false, this);
    if (GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, ECC_Pawn,
        FCollisionShape::MakeSphere(MeleeTraceRadius), Params))
    {
        TSet<AActor*> Damaged;
        for (const FHitResult& Hit : Hits)
        {
            APDAICharacter* Enemy = Cast<APDAICharacter>(Hit.GetActor());
            if (!Enemy || Damaged.Contains(Enemy)) continue;
            Damaged.Add(Enemy);
            Enemy->ApplyEnemyDamage(BaseDamage * DamageScale + (Attributes ? Attributes->Strength : 0));
            if (PoiseScale > 1.f) Enemy->SetAIState(EPDAIState::Stagger);
        }
    }
}

void APDCharacter::FindLockTarget()
{
    if (!GetWorld() || !FollowCamera) return;
    APDAICharacter* BestTarget = nullptr;
    float BestDistance = 2500.f;
    const FVector Origin = FollowCamera->GetComponentLocation();
    const FVector Forward = FollowCamera->GetForwardVector();
    for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
    {
        APDAICharacter* Candidate = *It;
        if (!IsValid(Candidate) || Candidate->EnemyHealth <= 0.f) continue;
        const FVector ToTarget = Candidate->GetActorLocation() - Origin;
        const float Distance = ToTarget.Size();
        if (Distance >= BestDistance || FVector::DotProduct(Forward, ToTarget.GetSafeNormal()) < .25f) continue;
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(TargetVisibility), true, this);
        if (GetWorld()->LineTraceSingleByChannel(Hit, Origin, Candidate->GetActorLocation(), ECC_Visibility, Params)
            && Hit.GetActor() != Candidate)
            continue;
        BestDistance = Distance;
        BestTarget = Candidate;
    }
    LockedTarget = BestTarget;
    bTargetLocked = IsValid(BestTarget);
}

void APDCharacter::CycleTarget(const FInputActionValue& Value)
{
    SwitchTarget(Value.Get<float>() >= 0.f ? 1 : -1);
}

void APDCharacter::CycleTargetNext()
{
    if (bTargetLocked) SwitchTarget(1);
    else SwitchWeapon(1);
}
void APDCharacter::CycleTargetPrevious()
{
    if (bTargetLocked) SwitchTarget(-1);
    else SwitchWeapon(-1);
}

void APDCharacter::SwitchWeapon(int32 Direction)
{
    if (WeaponLoadout.Num() < 2 || CombatState != EPDCombatState::Idle) return;
    int32 CurrentIndex = INDEX_NONE;
    for (int32 Index = 0; Index < WeaponLoadout.Num(); ++Index)
    {
        if (WeaponLoadout[Index] == EquippedWeapon)
        {
            CurrentIndex = Index;
            break;
        }
    }
    if (CurrentIndex < 0) CurrentIndex = 0;
    const int32 Count = WeaponLoadout.Num();
    const int32 NextIndex = (CurrentIndex + (Direction >= 0 ? 1 : -1) + Count) % Count;
    StopAim();
    bChargeAttackPending = false;
    CurrentAttackChargeAlpha = 0.f;
    EquippedWeapon = WeaponLoadout[NextIndex];
}

void APDCharacter::SwitchTarget(int32 Direction)
{
    if (!bTargetLocked || !GetWorld()) return;
    TArray<APDAICharacter*> Candidates;
    for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
        if (IsValid(*It) && (*It)->EnemyHealth > 0.f &&
            FVector::Distance(GetActorLocation(), (*It)->GetActorLocation()) < 3000.f)
            Candidates.Add(*It);
    Candidates.Sort([this](const APDAICharacter* A, const APDAICharacter* B) {
        if (!A || !B) return A != nullptr;
        return FVector::DistSquared(GetActorLocation(), A.GetActorLocation()) <
               FVector::DistSquared(GetActorLocation(), B.GetActorLocation());
    });
    if (Candidates.Num() < 2) return;
    int32 Index = Candidates.IndexOfByKey(LockedTarget.Get());
    Index = (Index + (Direction >= 0 ? 1 : -1) + Candidates.Num()) % Candidates.Num();
    LockedTarget = Candidates[Index];
}
