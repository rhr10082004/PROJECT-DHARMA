#include "PDCharacter.h"
#include "PDGameMode.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraShakeBase.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Algo/Sort.h"
#include "CollisionShape.h"
#include "Animation/AnimInstance.h"
#include "Sound/SoundBase.h"
#include "PDAttributes.h"
#include "PDWeaponData.h"
#include "PDProjectile.h"
#include "PDArchery.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "PDAICharacter.h"
#include "PDLivingWorldNPC.h"
#include "PDWorldSubsystem.h"
#include "PDAstraComponent.h"
#include "PDProgressionComponent.h"
#include "PDInventoryComponent.h"

APDCharacter::APDCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = ExplorationArmLength;
    SpringArm->SocketOffset = FVector(0.f, 75.f, 22.f);
    SpringArm->TargetOffset = FVector(0.f, 0.f, 58.f);
    SpringArm->bUsePawnControlRotation = true;
    SpringArm->bEnableCameraLag = true;
    SpringArm->CameraLagSpeed = 12.f;
    SpringArm->bEnableCameraRotationLag = true;
    SpringArm->CameraRotationLagSpeed = 16.f;
    SpringArm->bDoCollisionTest = true;
    SpringArm->ProbeSize = 14.f;
    SpringArm->ProbeChannel = ECC_Camera;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(SpringArm);
    FollowCamera->bUsePawnControlRotation = false;
    FollowCamera->SetFieldOfView(DefaultFOV);

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 520.f;
    GetCharacterMovement()->NavAgentProps.bCanCrouch = true;

    AstraComponent = CreateDefaultSubobject<UPDAstraComponent>(TEXT("AstraComponent"));
    ProgressionComponent = CreateDefaultSubobject<UPDProgressionComponent>(TEXT("ProgressionComponent"));
    InventoryComponent = CreateDefaultSubobject<UPDInventoryComponent>(TEXT("InventoryComponent"));

    UPDWeaponData* KodandaBow = CreateDefaultSubobject<UPDWeaponData>(TEXT("TrainingBow"));
    KodandaBow->WeaponId = TEXT("royal_bow");
    KodandaBow->DisplayName = FText::FromString(TEXT("Ayodhya Royal Bow"));
    KodandaBow->WeaponClass = EPDWeaponClass::Bow;
    KodandaBow->BaseDamage = 36.f;
    KodandaBow->PoiseDamage = 24.f;
    KodandaBow->bSupportsAim = true;
    KodandaBow->bSupportsCharge = true;
    KodandaBow->ProjectileBaseSpeed = 3200.f;
    KodandaBow->StaminaCostLight = 8.f;
    KodandaBow->ProjectileClass = APDProjectile::StaticClass();
    WeaponLoadout.Add(KodandaBow);

    UPDWeaponData* RoyalSword = CreateDefaultSubobject<UPDWeaponData>(TEXT("TrainingSword"));
    RoyalSword->WeaponId = TEXT("royal_sword");
    RoyalSword->DisplayName = FText::FromString(TEXT("Suryavansha Blade"));
    RoyalSword->WeaponClass = EPDWeaponClass::Sword;
    RoyalSword->BaseDamage = 28.f;
    RoyalSword->Reach = 185.f;
    RoyalSword->PoiseDamage = 22.f;
    RoyalSword->StaminaCostLight = 12.f;
    RoyalSword->StaminaCostHeavy = 24.f;
    WeaponLoadout.Add(RoyalSword);

    EquippedWeapon = KodandaBow;
    CharacterDisplayName = FText::FromString(TEXT("RAMA"));
}

void APDCharacter::BeginPlay()
{
    Super::BeginPlay();
    InitialSpawnTransform = GetActorTransform();
    RoyalArrow = LoadObject<UStaticMesh>(nullptr,
        TEXT("/Game/Dharma/Forest/Archery/SM_RoyalArrow.SM_RoyalArrow"));

    if (Attributes)
    {
        MaxHealth = Attributes->GetMaxHealth();
        Health = MaxHealth;
        MaxStamina = Attributes->GetMaxStamina();
        Stamina = MaxStamina;
    }

    if (ProgressionComponent)
    {
        ProgressionComponent->InitializeSkillTree(CharacterIdentity);
        Level = ProgressionComponent->Level;
    }
    if (AstraComponent)
    {
        AstraComponent->InitializeDefaultAstras();
    }
    if (InventoryComponent)
    {
        InventoryComponent->SeedDefaultQuiver();
        RangedAmmo = InventoryComponent->GetArrowCount(SelectedArrowType);
    }

    SetPlayableCharacterIdentity(CharacterIdentity, RamaAppearanceStage);
}

void APDCharacter::SetPlayableCharacterIdentity(EPDCharacterIdentity NewIdentity, ERamaAppearanceStage Stage)
{
    CharacterIdentity = NewIdentity;
    RamaAppearanceStage = Stage;

    switch (CharacterIdentity)
    {
    case EPDCharacterIdentity::Rama:
        CharacterDisplayName = FText::FromString(TEXT("RAMA"));
        break;
    case EPDCharacterIdentity::Lakshmana:
        CharacterDisplayName = FText::FromString(TEXT("LAKSHMANA"));
        break;
    case EPDCharacterIdentity::Hanuman:
        CharacterDisplayName = FText::FromString(TEXT("HANUMAN"));
        break;
    case EPDCharacterIdentity::Sita:
        CharacterDisplayName = FText::FromString(TEXT("SITA"));
        break;
    }

    RefreshAppearance();
    OnCharacterIdentityChanged(CharacterIdentity, RamaAppearanceStage);
}

void APDCharacter::UpdateCameraFraming(float DeltaSeconds)
{
    if (!SpringArm || !FollowCamera) return;

    const float DesiredArm = bAiming ? AimArmLength : (bBossFramingActive ? BossArmLength : ExplorationArmLength);
    const float DesiredFOV = bAiming ? AimFOV : DefaultFOV;
    const float ShoulderSign = bRightShoulder ? 1.f : -1.f;
    const FVector DesiredOffset(0.f, (bAiming ? 62.f : 75.f) * ShoulderSign, bAiming ? 26.f : 22.f);

    SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, DesiredArm, DeltaSeconds, 10.f);
    SpringArm->SocketOffset = FMath::VInterpTo(SpringArm->SocketOffset, DesiredOffset, DeltaSeconds, 10.f);
    FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, DesiredFOV, DeltaSeconds, 12.f));
}

void APDCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (CombatState == EPDCombatState::Dead || !GetWorld()) return;

    UpdateCameraFraming(DeltaSeconds);

    const float Now = GetWorld()->GetTimeSeconds();
    if (GetCharacterMovement()->MaxWalkSpeed > 520.f && GetVelocity().SizeSquared2D() > 10.f)
    {
        const float DrainRate = (ProgressionComponent && ProgressionComponent->HasSkill(TEXT("swift_step"))) ? 12.f : 18.f;
        Stamina = FMath::Max(0.f, Stamina - DrainRate * DeltaSeconds);
        if (Stamina <= 0.f) SprintStopped();
    }
    else if (Stamina < MaxStamina && CombatState != EPDCombatState::Dodging && Now >= StaminaRecoveryAllowedAt)
    {
        Stamina = FMath::Min(MaxStamina, Stamina + 24.f * DeltaSeconds);
    }

    if (DivineEnergy < MaxDivineEnergy && CombatState == EPDCombatState::Idle)
    {
        DivineEnergy = FMath::Min(MaxDivineEnergy, DivineEnergy + 4.f * DeltaSeconds);
    }

    if (bTargetLocked && IsValid(LockedTarget) && LockedTarget->EnemyHealth > 0.f && Controller)
    {
        const FVector AimDirection = (LockedTarget->GetActorLocation() + FVector(0.f, 0.f, 45.f)) - FollowCamera->GetComponentLocation();
        const FRotator Desired = AimDirection.Rotation();
        Controller->SetControlRotation(FMath::RInterpTo(Controller->GetControlRotation(), Desired, DeltaSeconds, 7.f));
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
    if (Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        ConfigureDesktopInput();
    }
    if (!DefaultMapping || !Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &APDCharacter::MoveForward);
        PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &APDCharacter::MoveRight);
        PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APDCharacter::Turn);
        PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APDCharacter::LookUp);
        PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
        PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
        PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &APDCharacter::SprintStarted);
        PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &APDCharacter::SprintStopped);
        PlayerInputComponent->BindAction(TEXT("Crouch"), IE_Pressed, this, &APDCharacter::ToggleCrouchAction);
        PlayerInputComponent->BindAction(TEXT("Dodge"), IE_Pressed, this, &APDCharacter::Dodge);
        PlayerInputComponent->BindAction(TEXT("Block"), IE_Pressed, this, &APDCharacter::StartBlocking);
        PlayerInputComponent->BindAction(TEXT("Block"), IE_Released, this, &APDCharacter::StopBlocking);
        PlayerInputComponent->BindAction(TEXT("Primary"), IE_Pressed, this, &APDCharacter::PrimaryActionStarted);
        PlayerInputComponent->BindAction(TEXT("Primary"), IE_Released, this, &APDCharacter::PrimaryActionReleased);
        PlayerInputComponent->BindAction(TEXT("Secondary"), IE_Pressed, this, &APDCharacter::SecondaryActionStarted);
        PlayerInputComponent->BindAction(TEXT("Secondary"), IE_Released, this, &APDCharacter::SecondaryActionReleased);
        PlayerInputComponent->BindAction(TEXT("TargetLock"), IE_Pressed, this, &APDCharacter::ToggleTargetLock);
        PlayerInputComponent->BindAction(TEXT("TargetNext"), IE_Pressed, this, &APDCharacter::CycleTargetNext);
        PlayerInputComponent->BindAction(TEXT("TargetPrevious"), IE_Pressed, this, &APDCharacter::CycleTargetPrevious);
        PlayerInputComponent->BindAction(TEXT("CameraSwitch"), IE_Pressed, this, &APDCharacter::SwitchShoulder);
        PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &APDCharacter::InteractPressed);
        PlayerInputComponent->BindAction(TEXT("Finisher"), IE_Pressed, this, &APDCharacter::ExecuteFinisher);
        PlayerInputComponent->BindAction(TEXT("Ability"), IE_Pressed, this, &APDCharacter::ActivateSpecialAbility);
        PlayerInputComponent->BindAction(TEXT("Astra1"), IE_Pressed, this, &APDCharacter::InvokeAstraSlot1);
        PlayerInputComponent->BindAction(TEXT("Astra2"), IE_Pressed, this, &APDCharacter::InvokeAstraSlot2);
        PlayerInputComponent->BindAction(TEXT("Astra3"), IE_Pressed, this, &APDCharacter::InvokeAstraSlot3);
        PlayerInputComponent->BindAction(TEXT("Astra4"), IE_Pressed, this, &APDCharacter::InvokeAstraSlot4);
        PlayerInputComponent->BindAction(TEXT("Heal"), IE_Pressed, this, &APDCharacter::UseHealingCharge);
        PlayerInputComponent->BindAction(TEXT("Reload"), IE_Pressed, this, &APDCharacter::NockNextArrow);
        PlayerInputComponent->BindAction(TEXT("Inventory"), IE_Pressed, this, &APDCharacter::OnInventoryPressed);
        PlayerInputComponent->BindAction(TEXT("SkillTree"), IE_Pressed, this, &APDCharacter::OnSkillTreePressed);
        PlayerInputComponent->BindAction(TEXT("QuestJournal"), IE_Pressed, this, &APDCharacter::OnQuestJournalPressed);
        PlayerInputComponent->BindAction(TEXT("WorldMap"), IE_Pressed, this, &APDCharacter::OnWorldMapPressed);
        PlayerInputComponent->BindAction(TEXT("Pause"), IE_Pressed, this, &APDCharacter::OnPausePressed);
        PlayerInputComponent->BindAction(TEXT("Confirm"), IE_Pressed, this, &APDCharacter::OnConfirmPressed);
    }

    if (UEnhancedInputComponent* Enhanced = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction) Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APDCharacter::Move);
        if (LookAction) Enhanced->BindAction(LookAction, ETriggerEvent::Triggered, this, &APDCharacter::Look);
        if (JumpAction)
        {
            Enhanced->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
            Enhanced->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }
        if (RuntimeMapping)
        {
            Enhanced->BindAction(ExtraActions.FindChecked(TEXT("Confirm")).Get(), ETriggerEvent::Started, this, &APDCharacter::OnConfirmPressed);
            Enhanced->BindAction(ExtraActions.FindChecked(TEXT("Astra1")).Get(), ETriggerEvent::Started, this, &APDCharacter::InvokeAstraSlot1);
            Enhanced->BindAction(ExtraActions.FindChecked(TEXT("Astra2")).Get(), ETriggerEvent::Started, this, &APDCharacter::InvokeAstraSlot2);
            Enhanced->BindAction(ExtraActions.FindChecked(TEXT("Astra3")).Get(), ETriggerEvent::Started, this, &APDCharacter::InvokeAstraSlot3);
            Enhanced->BindAction(ExtraActions.FindChecked(TEXT("Astra4")).Get(), ETriggerEvent::Started, this, &APDCharacter::InvokeAstraSlot4);
        }
        if (SprintAction) Enhanced->BindAction(SprintAction, ETriggerEvent::Started, this, &APDCharacter::SprintStarted);
        if (SprintAction) Enhanced->BindAction(SprintAction, ETriggerEvent::Completed, this, &APDCharacter::SprintStopped);
        if (CrouchAction) Enhanced->BindAction(CrouchAction, ETriggerEvent::Started, this, &APDCharacter::ToggleCrouchAction);
        if (DodgeAction) Enhanced->BindAction(DodgeAction, ETriggerEvent::Started, this, &APDCharacter::Dodge);
        if (LightAttackAction) Enhanced->BindAction(LightAttackAction, ETriggerEvent::Started, this, &APDCharacter::LightAttack);
        if (HeavyAttackAction) Enhanced->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &APDCharacter::HeavyAttack);
        if (BlockAction) Enhanced->BindAction(BlockAction, ETriggerEvent::Started, this, &APDCharacter::StartBlocking);
        if (BlockAction) Enhanced->BindAction(BlockAction, ETriggerEvent::Completed, this, &APDCharacter::StopBlocking);
        if (SwitchCameraAction) Enhanced->BindAction(SwitchCameraAction, ETriggerEvent::Started, this, &APDCharacter::SwitchShoulder);
        if (TargetLockAction) Enhanced->BindAction(TargetLockAction, ETriggerEvent::Started, this, &APDCharacter::ToggleTargetLock);
        if (AimAction) Enhanced->BindAction(AimAction, ETriggerEvent::Started, this, &APDCharacter::StartAim);
        if (AimAction) Enhanced->BindAction(AimAction, ETriggerEvent::Completed, this, &APDCharacter::StopAim);
        if (PrimaryAction) Enhanced->BindAction(PrimaryAction, ETriggerEvent::Started, this, &APDCharacter::PrimaryActionStarted);
        if (PrimaryAction) Enhanced->BindAction(PrimaryAction, ETriggerEvent::Completed, this, &APDCharacter::PrimaryActionReleased);
        if (SecondaryAction) Enhanced->BindAction(SecondaryAction, ETriggerEvent::Started, this, &APDCharacter::SecondaryActionStarted);
        if (SecondaryAction) Enhanced->BindAction(SecondaryAction, ETriggerEvent::Completed, this, &APDCharacter::SecondaryActionReleased);
        if (TargetCycleAction) Enhanced->BindAction(TargetCycleAction, ETriggerEvent::Triggered, this, &APDCharacter::CycleTarget);
        if (WeaponCycleAction) Enhanced->BindAction(WeaponCycleAction, ETriggerEvent::Triggered, this, &APDCharacter::CycleWeaponAction);
        if (HealAction) Enhanced->BindAction(HealAction, ETriggerEvent::Started, this, &APDCharacter::UseHealingCharge);
        if (NockArrowAction) Enhanced->BindAction(NockArrowAction, ETriggerEvent::Started, this, &APDCharacter::NockNextArrow);
        if (InteractAction) Enhanced->BindAction(InteractAction, ETriggerEvent::Started, this, &APDCharacter::InteractPressed);
        if (FinisherAction) Enhanced->BindAction(FinisherAction, ETriggerEvent::Started, this, &APDCharacter::ExecuteFinisher);
        if (AbilityAction) Enhanced->BindAction(AbilityAction, ETriggerEvent::Started, this, &APDCharacter::ActivateSpecialAbility);
        if (InventoryAction) Enhanced->BindAction(InventoryAction, ETriggerEvent::Started, this, &APDCharacter::OnInventoryPressed);
        if (SkillTreeAction) Enhanced->BindAction(SkillTreeAction, ETriggerEvent::Started, this, &APDCharacter::OnSkillTreePressed);
        if (JournalAction) Enhanced->BindAction(JournalAction, ETriggerEvent::Started, this, &APDCharacter::OnQuestJournalPressed);
        if (MapAction) Enhanced->BindAction(MapAction, ETriggerEvent::Started, this, &APDCharacter::OnWorldMapPressed);
        if (PauseAction) Enhanced->BindAction(PauseAction, ETriggerEvent::Started, this, &APDCharacter::OnPausePressed);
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
    {
        UnCrouch();
        GetCharacterMovement()->MaxWalkSpeed = CharacterIdentity == EPDCharacterIdentity::Hanuman ? 840.f : 760.f;
    }
}

void APDCharacter::SprintStopped()
{
    GetCharacterMovement()->MaxWalkSpeed = 520.f;
    StaminaRecoveryAllowedAt = GetWorld() ? GetWorld()->GetTimeSeconds() + 0.75f : 0.f;
}

void APDCharacter::ToggleCrouchAction()
{
    if (CombatState != EPDCombatState::Idle) return;
    if (bIsCrouched) UnCrouch();
    else Crouch();
}

void APDCharacter::LightAttack()
{
    if (!GetWorld()) return;
    if (CombatState == EPDCombatState::LightAttack || CombatState == EPDCombatState::HeavyAttack)
    {
        bBufferedLightAttack = true;
        return;
    }

    const float Cost = EquippedWeapon ? EquippedWeapon->StaminaCostLight : 12.f;
    if (Stamina < Cost || CombatState != EPDCombatState::Idle) return;

    const float Now = GetWorld()->GetTimeSeconds();
    if (Now > ComboResetAt)
    {
        LightComboIndex = 0;
    }

    Stamina -= Cost;
    StaminaRecoveryAllowedAt = Now + 0.85f;
    CombatState = EPDCombatState::LightAttack;

    const bool bIsRiposte = Now <= RiposteWindowEnd;
    const bool bIsRunning = GetVelocity().SizeSquared2D() > FMath::Square(580.f);
    const float DamageScale = (bIsRiposte ? 1.75f : bIsRunning ? 1.25f : 1.f + LightComboIndex * 0.15f);
    const float PoiseScale = bIsRiposte ? 2.2f : (1.f + LightComboIndex * 0.2f);
    LightComboIndex = (LightComboIndex + 1) % 3;
    ComboResetAt = Now + 1.45f;

    if (EquippedWeapon && GetMesh() && GetMesh()->GetAnimInstance())
    {
        UAnimMontage* MontageToPlay = nullptr;
        if (EquippedWeapon->LightComboMontages.IsValidIndex(LightComboIndex) && !EquippedWeapon->LightComboMontages[LightComboIndex].IsNull())
        {
            MontageToPlay = EquippedWeapon->LightComboMontages[LightComboIndex].LoadSynchronous();
        }
        else if (!EquippedWeapon->LightMontage.IsNull())
        {
            MontageToPlay = EquippedWeapon->LightMontage.LoadSynchronous();
        }
        if (MontageToPlay) GetMesh()->GetAnimInstance()->Montage_Play(MontageToPlay);
    }

    const float HitDelay = EquippedWeapon ? EquippedWeapon->StartupSeconds : 0.15f;
    const float Speed = EquippedWeapon ? FMath::Max(0.4f, EquippedWeapon->AttackSpeed) : 1.f;
    const float Recovery = (EquippedWeapon ? EquippedWeapon->RecoverySeconds : 0.56f) / Speed;

    GetWorldTimerManager().SetTimer(AttackHitFrameTimerHandle, [this, DamageScale, PoiseScale]() {
        PerformMeleeHit(DamageScale, PoiseScale);
    }, HitDelay, false);

    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState == EPDCombatState::LightAttack)
        {
            CombatState = EPDCombatState::Idle;
            ConsumeBufferedAttack();
        }
    }, Recovery, false);
}

void APDCharacter::HeavyAttack()
{
    if (!GetWorld()) return;
    if (CombatState == EPDCombatState::LightAttack)
    {
        bBufferedHeavyAttack = true;
        return;
    }

    const float Cost = EquippedWeapon ? EquippedWeapon->StaminaCostHeavy : 24.f;
    if (Stamina < Cost || CombatState != EPDCombatState::Idle) return;

    Stamina -= Cost;
    StaminaRecoveryAllowedAt = GetWorld()->GetTimeSeconds() + 1.15f;
    CombatState = EPDCombatState::HeavyAttack;

    if (EquippedWeapon && !EquippedWeapon->HeavyMontage.IsNull() && GetMesh() && GetMesh()->GetAnimInstance())
    {
        GetMesh()->GetAnimInstance()->Montage_Play(EquippedWeapon->HeavyMontage.LoadSynchronous());
    }

    GetWorldTimerManager().SetTimer(AttackHitFrameTimerHandle, [this]() {
        PerformMeleeHit(1.55f + CurrentAttackChargeAlpha * 0.9f, 2.0f + CurrentAttackChargeAlpha);
        CurrentAttackChargeAlpha = 0.f;
    }, 0.32f, false);

    const float Speed = EquippedWeapon ? FMath::Max(0.4f, EquippedWeapon->AttackSpeed) : 1.f;
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState == EPDCombatState::HeavyAttack)
        {
            CombatState = EPDCombatState::Idle;
            ConsumeBufferedAttack();
        }
    }, 1.05f / Speed, false);
}

void APDCharacter::ConsumeBufferedAttack()
{
    if (bBufferedHeavyAttack)
    {
        bBufferedHeavyAttack = false;
        bBufferedLightAttack = false;
        HeavyAttack();
    }
    else if (bBufferedLightAttack)
    {
        bBufferedLightAttack = false;
        LightAttack();
    }
}

void APDCharacter::ExecuteFinisher()
{
    if (!GetWorld() || CombatState != EPDCombatState::Idle) return;

    APDAICharacter* Target = nullptr;
    float BestDist = 260.f;
    for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
    {
        APDAICharacter* Candidate = *It;
        if (!IsValid(Candidate) || Candidate->EnemyHealth <= 0.f || !Candidate->bExposedToFinisher) continue;
        const float Dist = FVector::Distance(GetActorLocation(), Candidate->GetActorLocation());
        if (Dist < BestDist)
        {
            BestDist = Dist;
            Target = Candidate;
        }
    }
    if (!Target) return;

    CombatState = EPDCombatState::Finisher;
    SetActorRotation((Target->GetActorLocation() - GetActorLocation()).Rotation());
    if (EquippedWeapon && !EquippedWeapon->FinisherMontage.IsNull() && GetMesh() && GetMesh()->GetAnimInstance())
    {
        GetMesh()->GetAnimInstance()->Montage_Play(EquippedWeapon->FinisherMontage.LoadSynchronous());
    }

    const float FinisherDamage = (EquippedWeapon ? EquippedWeapon->GetEffectiveDamage() : 30.f) * 3.2f;
    Target->ApplyCombatDamage(FinisherDamage, 999.f, this, Target->GetActorLocation(), false);
    DivineEnergy = FMath::Min(MaxDivineEnergy, DivineEnergy + 20.f);

    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState == EPDCombatState::Finisher) CombatState = EPDCombatState::Idle;
    }, 0.8f, false);
}

void APDCharacter::ActivateSpecialAbility()
{
    if (CombatState != EPDCombatState::Idle) return;

    if (CharacterIdentity == EPDCharacterIdentity::Hanuman)
    {
        if (DivineEnergy >= 25.f)
        {
            DivineEnergy -= 25.f;
            bHanumanEnlarged = !bHanumanEnlarged;
            SetActorScale3D(bHanumanEnlarged ? FVector(1.35f) : FVector(1.f));
            LaunchCharacter(FVector(0.f, 0.f, 680.f) + GetActorForwardVector() * 420.f, true, true);
        }
    }
    else if (AstraComponent)
    {
        InvokeAstraSlot(0);
    }

    OnAbilityPressed();
}

void APDCharacter::InvokeAstraSlot(int32 SlotIndex)
{
    if (!AstraComponent) return;
    const FVector AimPoint = GetAimPoint();
    const FVector SpawnLoc = GetMesh() && GetMesh()->DoesSocketExist(TEXT("WeaponSocket"))
        ? GetMesh()->GetSocketLocation(TEXT("WeaponSocket"))
        : GetActorLocation() + GetActorForwardVector() * 65.f + FVector(0.f, 0.f, 55.f);
    AstraComponent->ActivateAstraSlot(SlotIndex, SpawnLoc, (AimPoint - SpawnLoc).Rotation());
}

void APDCharacter::StartBlocking()
{
    if (CombatState != EPDCombatState::Idle || !GetWorld()) return;
    CombatState = EPDCombatState::Blocking;
    const float Now = GetWorld()->GetTimeSeconds();
    const float Bonus = ProgressionComponent ? ProgressionComponent->ParryWindowBonusSeconds : 0.f;
    ParryWindowStart = Now;
    ParryWindowEnd = Now + 0.24f + Bonus;
}

void APDCharacter::StopBlocking()
{
    if (CombatState == EPDCombatState::Blocking) CombatState = EPDCombatState::Idle;
}

void APDCharacter::Dodge()
{
    if (Stamina < 18.f || CombatState != EPDCombatState::Idle || !GetWorld()) return;
    Stamina -= 18.f;
    const float Now = GetWorld()->GetTimeSeconds();
    StaminaRecoveryAllowedAt = Now + 0.8f;
    CombatState = EPDCombatState::Dodging;
    const float BonusIFrames = (ProgressionComponent && ProgressionComponent->HasSkill(TEXT("swift_step"))) ? 0.1f : 0.f;
    DodgeInvulnerabilityEnd = Now + 0.4f + BonusIFrames;

    const FVector DodgeDirection = LastMoveDirection.IsNearlyZero() ? GetActorForwardVector() : LastMoveDirection;
    LaunchCharacter(DodgeDirection * 660.f + FVector::UpVector * 90.f, true, true);
    GetWorldTimerManager().SetTimer(DodgeTimerHandle, [this]() {
        if (CombatState == EPDCombatState::Dodging) CombatState = EPDCombatState::Idle;
    }, 0.52f, false);
}

void APDCharacter::SwitchCamera() { SwitchShoulder(); }
void APDCharacter::SwitchShoulder() { bRightShoulder = !bRightShoulder; }
void APDCharacter::SetBossFraming(bool bBossActive) { bBossFramingActive = bBossActive; }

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

void APDCharacter::ApplyDamage(float Damage) { ApplyDamageFrom(nullptr, Damage); }

void APDCharacter::ApplyDamageFrom(AActor* Source, float Damage)
{
    if (!GetWorld() || CombatState == EPDCombatState::Dead) return;
    const float Now = GetWorld()->GetTimeSeconds();
    if (Now <= DodgeInvulnerabilityEnd)
    {
        DivineEnergy = FMath::Min(MaxDivineEnergy, DivineEnergy + 8.f);
        return;
    }

    if (CombatState == EPDCombatState::Blocking)
    {
        if (Now >= ParryWindowStart && Now <= ParryWindowEnd)
        {
            if (APDAICharacter* Attacker = Cast<APDAICharacter>(Source))
            {
                Attacker->bExposedToFinisher = true;
                Attacker->SetAIState(EPDAIState::Stagger);
            }
            RiposteWindowEnd = Now + 1.5f;
            DivineEnergy = FMath::Min(MaxDivineEnergy, DivineEnergy + 15.f);
            CombatState = EPDCombatState::Idle;
            return;
        }
        Damage *= 0.25f;
        Stamina = FMath::Max(0.f, Stamina - Damage * 1.4f);
        if (Stamina <= 0.f) Damage *= 1.85f;
    }

    Health = FMath::Max(0.f, Health - Damage);
    if (Health <= 0.f)
    {
        CombatState = EPDCombatState::Dead;
        StopAim();
        GetCharacterMovement()->DisableMovement();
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
        }, 0.38f, false);
    }
}

void APDCharacter::UseHealingCharge()
{
    if (HealingCharges <= 0 || Health >= MaxHealth || CombatState != EPDCombatState::Idle) return;
    HealingCharges--;
    CombatState = EPDCombatState::Healing;
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState != EPDCombatState::Healing) return;
        Health = FMath::Min(MaxHealth, Health + MaxHealth * 0.45f);
        CombatState = EPDCombatState::Idle;
    }, 0.95f, false);
}

bool APDCharacter::RecoverUnbankedCurrency()
{
    if (!bHasRecoverableCache || RecoverableResolveCurrency <= 0 ||
        FVector::DistSquared(GetActorLocation(), DeathCacheLocation) > FMath::Square(240.f))
    {
        return false;
    }
    UnbankedResolveCurrency += RecoverableResolveCurrency;
    RecoverableResolveCurrency = 0;
    bHasRecoverableCache = false;
    return true;
}

void APDCharacter::InteractPressed()
{
    if (CombatState != EPDCombatState::Idle) return;
    if (RecoverUnbankedCurrency()) return;

    if (GetWorld())
    {
        if (auto* Mode = GetWorld()->GetAuthGameMode<APDGameMode>())
        {
            if (Mode->TryForestInteraction(this) || Mode->TryRoyalScene(this)) return;
        }
        for (TActorIterator<APDLivingWorldNPC> It(GetWorld()); It; ++It)
        {
            APDLivingWorldNPC* NPC = *It;
            if (IsValid(NPC) && FVector::Distance(GetActorLocation(), NPC->GetActorLocation()) <= 260.f)
            {
                NPC->TriggerInteraction(this);
                break;
            }
        }
    }

    OnInteractPressed();
}

void APDCharacter::RespawnAtCheckpoint()
{
    if (CombatState != EPDCombatState::Dead || !GetWorld()) return;
    bool bRestored = false;
    if (UPDWorldSubsystem* WorldState = GetWorld()->GetSubsystem<UPDWorldSubsystem>())
    {
        bRestored = WorldState->RestoreLatestCheckpoint(this);
    }
    if (!bRestored) SetActorTransform(InitialSpawnTransform);

    Health = MaxHealth;
    Stamina = MaxStamina;
    DivineEnergy = MaxDivineEnergy;
    HealingCharges = 3;
    bAiming = false;
    bTargetLocked = false;
    LockedTarget = nullptr;
    CombatState = EPDCombatState::Idle;
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    SetActorEnableCollision(true);
}

void APDCharacter::StartAim()
{
    if (!EquippedWeapon || !EquippedWeapon->bSupportsAim || CombatState != EPDCombatState::Idle) return;
    bAiming = true;
    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
}

void APDCharacter::StopAim()
{
    if (!bAiming) return;
    bAiming = false;
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

void APDCharacter::ToggleAim()
{
    if (bAiming) StopAim();
    else StartAim();
}

void APDCharacter::NockNextArrow()
{
    if (!EquippedWeapon || EquippedWeapon->WeaponClass != EPDWeaponClass::Bow || CombatState != EPDCombatState::Idle) return;
    if (InventoryComponent && InventoryComponent->GetArrowCount(SelectedArrowType) <= 0)
    {
        CycleArrowType();
    }

    const int32 Available = InventoryComponent ? InventoryComponent->GetArrowCount(SelectedArrowType) : RangedAmmo;
    if (Available <= 0) return;

    CombatState = EPDCombatState::NockingArrow;
    if (!EquippedWeapon->NockArrowMontage.IsNull() && GetMesh() && GetMesh()->GetAnimInstance())
    {
        GetMesh()->GetAnimInstance()->Montage_Play(EquippedWeapon->NockArrowMontage.LoadSynchronous());
    }

    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState != EPDCombatState::NockingArrow) return;
        bArrowNocked = true;
        RangedAmmo = InventoryComponent ? InventoryComponent->GetArrowCount(SelectedArrowType) : RangedAmmo;
        CombatState = EPDCombatState::Idle;
    }, 0.35f, false);
}

void APDCharacter::CycleArrowType()
{
    const TArray<EPDArrowType> Types = {
        EPDArrowType::Standard, EPDArrowType::Piercing, EPDArrowType::Agni,
        EPDArrowType::Varuna, EPDArrowType::Vayu, EPDArrowType::Celestial
    };
    const int32 CurrentIdx = Types.IndexOfByKey(SelectedArrowType);
    for (int32 Offset = 1; Offset <= Types.Num(); ++Offset)
    {
        const auto Next = Types[(CurrentIdx + Offset) % Types.Num()];
        if (InventoryComponent && InventoryComponent->GetArrowCount(Next) <= 0) continue;
        SelectedArrowType = Next;
        break;
    }
    if (InventoryComponent)
    {
        RangedAmmo = InventoryComponent->GetArrowCount(SelectedArrowType);
    }
}

void APDCharacter::PrimaryActionStarted()
{
    if (CombatState != EPDCombatState::Idle || !EquippedWeapon || !GetWorld()) return;
    if (EquippedWeapon->WeaponClass == EPDWeaponClass::Bow)
    {
        if (!bArrowNocked)
        {
            NockNextArrow();
            return;
        }
        bChargeAttackPending = EquippedWeapon->bSupportsCharge;
        ChargeStartedAt = GetWorld()->GetTimeSeconds();
        if (!bChargeAttackPending) FireRangedAttack(0.f);
        return;
    }
    if (EquippedWeapon->WeaponClass == EPDWeaponClass::MythicWeapon || EquippedWeapon->WeaponClass == EPDWeaponClass::Gada)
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
    if (!bChargeAttackPending || !EquippedWeapon || !GetWorld()) return;
    const float Elapsed = FMath::Max(0.f, GetWorld()->GetTimeSeconds() - ChargeStartedAt);
    const float Alpha = FMath::Clamp(Elapsed / FMath::Max(0.1f, EquippedWeapon->MaxChargeSeconds), 0.f, 1.f);
    bChargeAttackPending = false;
    if (EquippedWeapon->WeaponClass == EPDWeaponClass::Bow)
    {
        FireRangedAttack(Alpha);
    }
    else if (CombatState == EPDCombatState::Idle)
    {
        CurrentAttackChargeAlpha = EquippedWeapon->bSupportsCharge ? Alpha : 0.f;
        HeavyAttack();
    }
}

void APDCharacter::SecondaryActionStarted()
{
    if (!EquippedWeapon || CombatState != EPDCombatState::Idle || !GetWorld()) return;
    if (EquippedWeapon->bSupportsAim)
    {
        if (bToggleAim) ToggleAim();
        else StartAim();
        return;
    }
    ChargeStartedAt = GetWorld()->GetTimeSeconds();
    bChargeAttackPending = EquippedWeapon->bSupportsCharge;
    if (!bChargeAttackPending) HeavyAttack();
}

void APDCharacter::SecondaryActionReleased()
{
    if (bAiming && !bToggleAim)
    {
        StopAim();
        return;
    }
    if (!bChargeAttackPending || !EquippedWeapon || !GetWorld()) return;
    const float Elapsed = FMath::Max(0.f, GetWorld()->GetTimeSeconds() - ChargeStartedAt);
    bChargeAttackPending = false;
    if (Elapsed >= 0.2f && CombatState == EPDCombatState::Idle)
    {
        CurrentAttackChargeAlpha = FMath::Clamp(Elapsed / FMath::Max(0.1f, EquippedWeapon->MaxChargeSeconds), 0.f, 1.f);
        HeavyAttack();
    }
}

FVector APDCharacter::GetAimPoint() const
{
    if (bTargetLocked && IsValid(LockedTarget))
    {
        return LockedTarget->GetActorLocation() + FVector(0.f, 0.f, 65.f);
    }
    if (!FollowCamera || !GetWorld())
    {
        return GetActorLocation() + GetActorForwardVector() * 10000.f;
    }

    const FVector Origin = FollowCamera->GetComponentLocation();
    const FVector Direction = FollowCamera->GetForwardVector();
    const FVector End = Origin + Direction * 14000.f;

    // Preserve precision shots when the reticle already intersects a target.
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(PlayerAiming), true, this);
    const bool bDirect = GetWorld()->LineTraceSingleByChannel(Hit, Origin, End, ECC_Visibility, Params);
    if (bDirect && Cast<APDAICharacter>(Hit.GetActor())) return Hit.ImpactPoint;
    if (bAimAssistEnabled)
    {
        APDAICharacter* BestAssistTarget = nullptr;
        float BestDot = bAiming ? .9994f : .995f;
        for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
        {
            APDAICharacter* Candidate = *It;
            if (!IsValid(Candidate) || Candidate->EnemyHealth <= 0.f) continue;
            const FVector ToCandidate = (Candidate->GetActorLocation() + FVector(0.f, 0.f, 55.f) - Origin);
            if (ToCandidate.Size() > 5000.f) continue;
            const float Dot = FVector::DotProduct(Direction, ToCandidate.GetSafeNormal());
            if (Dot > BestDot)
            {
                FHitResult Cover;
                if (GetWorld()->LineTraceSingleByChannel(Cover, Origin, Origin+ToCandidate, ECC_Visibility, Params)
                    && Cover.GetActor() != Candidate) continue;
                BestDot = Dot;
                BestAssistTarget = Candidate;
            }
        }
        if (BestAssistTarget)
        {
            return BestAssistTarget->GetActorLocation() + FVector(0.f, 0.f, 60.f);
        }
    }

    return bDirect ? Hit.ImpactPoint : End;
}

void APDCharacter::FireRangedAttack(float ChargeAlpha)
{
    if (!EquippedWeapon || EquippedWeapon->WeaponClass != EPDWeaponClass::Bow ||
        CombatState != EPDCombatState::Idle || !GetWorld())
    {
        return;
    }

    if (Stamina < EquippedWeapon->StaminaCostLight || (!InventoryComponent && RangedAmmo <= 0)) return;
    if (InventoryComponent && !InventoryComponent->ConsumeArrow(SelectedArrowType))
    {
        bArrowNocked = false;
        return;
    }
    RangedAmmo = InventoryComponent ? InventoryComponent->GetArrowCount(SelectedArrowType) : FMath::Max(0, RangedAmmo - 1);
    Stamina -= EquippedWeapon->StaminaCostLight;
    StaminaRecoveryAllowedAt = GetWorld()->GetTimeSeconds() + 0.75f;
    CombatState = EPDCombatState::LightAttack;
    bArrowNocked = false;

    const FVector AimPoint = GetAimPoint();
    const FVector SpawnLocation = GetMesh() && GetMesh()->DoesSocketExist(TEXT("WeaponSocket"))
        ? GetMesh()->GetSocketLocation(TEXT("WeaponSocket"))
        : GetActorLocation() + GetActorForwardVector() * 60.f + FVector(0.f, 0.f, 55.f);

    const float Mastery = ProgressionComponent ? ProgressionComponent->BowMasteryMultiplier : 1.f;
    const float Damage = EquippedWeapon->GetEffectiveDamage() * Mastery * (1.f + FMath::Clamp(ChargeAlpha, 0.f, 1.f) * 0.85f);
    const float Speed = FMath::Max(400.f, EquippedWeapon->ProjectileBaseSpeed + FMath::Clamp(ChargeAlpha,0.f,1.f) * 1100.f);

    TSubclassOf<APDProjectile> ProjectileType = EquippedWeapon->ProjectileClass
        ? EquippedWeapon->ProjectileClass
        : TSubclassOf<APDProjectile>(APDProjectile::StaticClass());

    FVector AimDelta = AimPoint - SpawnLocation;
    const APDProjectile* Defaults = ProjectileType.GetDefaultObject();
    if (Defaults && Defaults->ProjectileMovement)
    {
        const double Gravity = -GetWorld()->GetGravityZ()*Defaults->ProjectileMovement->ProjectileGravityScale;
        const double Duration = DharmaArchery::FlightTime(AimDelta.Size2D(),AimDelta.Z,Speed,Gravity);
        AimDelta.Z += .5*Gravity*Duration*Duration;
    }
    const FRotator AimRotation = AimDelta.Rotation();
    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.Instigator = this;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    if (APDProjectile* Projectile = GetWorld()->SpawnActor<APDProjectile>(ProjectileType, SpawnLocation, AimRotation, SpawnParams))
    {
        Projectile->InitializeProjectile(this, Damage, Speed, SelectedArrowType, SelectedArrowType == EPDArrowType::Celestial);
    }

    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, [this]() {
        if (CombatState == EPDCombatState::LightAttack)
        {
            CombatState = EPDCombatState::Idle;
            bArrowNocked = RangedAmmo > 0;
        }
    }, 0.36f, false);
}

void APDCharacter::PerformMeleeHit(float DamageScale, float PoiseScale)
{
    if (!GetWorld() || (CombatState != EPDCombatState::LightAttack && CombatState != EPDCombatState::HeavyAttack))
    {
        return;
    }

    const float BaseDamage = EquippedWeapon ? EquippedWeapon->GetEffectiveDamage() : 26.f;
    const float Mastery = ProgressionComponent ? ProgressionComponent->MeleeMasteryMultiplier : 1.f;
    const float PoiseBase = EquippedWeapon ? EquippedWeapon->PoiseDamage : 20.f;
    const float Reach = EquippedWeapon ? EquippedWeapon->Reach : MeleeTraceDistance;

    const FVector AttackDirection = bTargetLocked && IsValid(LockedTarget)
        ? (LockedTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal()
        : GetActorForwardVector();
    const FVector Start = GetActorLocation() + FVector(0.f, 0.f, 50.f) + AttackDirection * 35.f;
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
            if (!Enemy || Damaged.Contains(Enemy) || Enemy->EnemyHealth <= 0.f) continue;

            FHitResult Obstruction;
            if (GetWorld()->LineTraceSingleByChannel(Obstruction, Start, Enemy->GetActorLocation() + FVector(0.f, 0.f, 45.f), ECC_Visibility, Params)
                && Obstruction.GetActor() != Enemy)
            {
                continue;
            }

            Damaged.Add(Enemy);
            const float FinalDamage = BaseDamage * Mastery * DamageScale + (Attributes ? Attributes->Strength * 0.8f : 0.f);
            Enemy->ApplyCombatDamage(FinalDamage, PoiseBase * PoiseScale, this, Hit.ImpactPoint, false);

            if (CombatCameraShake && Cast<APlayerController>(Controller))
            {
                Cast<APlayerController>(Controller)->ClientStartCameraShake(CombatCameraShake, 0.45f);
            }
        }
    }
}

void APDCharacter::FindLockTarget()
{
    if (!GetWorld() || !FollowCamera) return;
    APDAICharacter* BestTarget = nullptr;
    float BestDistance = 2600.f;
    const FVector Origin = FollowCamera->GetComponentLocation();
    const FVector Forward = FollowCamera->GetForwardVector();

    for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
    {
        APDAICharacter* Candidate = *It;
        if (!IsValid(Candidate) || Candidate->EnemyHealth <= 0.f) continue;
        const FVector ToTarget = Candidate->GetActorLocation() - Origin;
        const float Distance = ToTarget.Size();
        if (Distance >= BestDistance || FVector::DotProduct(Forward, ToTarget.GetSafeNormal()) < 0.25f) continue;

        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(TargetVisibility), true, this);
        if (GetWorld()->LineTraceSingleByChannel(Hit, Origin, Candidate->GetActorLocation() + FVector(0.f, 0.f, 45.f), ECC_Visibility, Params)
            && Hit.GetActor() != Candidate)
        {
            continue;
        }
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

void APDCharacter::CycleWeaponAction(const FInputActionValue& Value)
{
    SwitchWeapon(Value.Get<float>() >= 0.f ? 1 : -1);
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
    int32 CurrentIndex = WeaponLoadout.IndexOfByKey(EquippedWeapon);
    if (CurrentIndex < 0) CurrentIndex = 0;
    const int32 Count = WeaponLoadout.Num();
    const int32 NextIndex = (CurrentIndex + (Direction >= 0 ? 1 : -1) + Count) % Count;
    StopAim();
    EquippedWeapon = WeaponLoadout[NextIndex];
}

void APDCharacter::SwitchTarget(int32 Direction)
{
    if (!bTargetLocked || !GetWorld()) return;
    TArray<APDAICharacter*> Candidates;
    for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
    {
        if (IsValid(*It) && (*It)->EnemyHealth > 0.f &&
            FVector::Distance(GetActorLocation(), (*It)->GetActorLocation()) < 3000.f)
        {
            Candidates.Add(*It);
        }
    }

    Algo::Sort(Candidates, [this](const APDAICharacter* A, const APDAICharacter* B) {
        if (!A || !B) return A != nullptr;
        return FVector::DistSquared(GetActorLocation(), A->GetActorLocation()) <
               FVector::DistSquared(GetActorLocation(), B->GetActorLocation());
    });

    if (Candidates.Num() < 2) return;
    int32 Index = Candidates.IndexOfByKey(LockedTarget.Get());
    if (Index == INDEX_NONE) Index = 0;
    Index = (Index + (Direction >= 0 ? 1 : -1) + Candidates.Num()) % Candidates.Num();
    LockedTarget = Candidates[Index];
}
