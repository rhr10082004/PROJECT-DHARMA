#include "PDAstraComponent.h"
#include "PDCharacter.h"
#include "PDGameMode.h"
#include "PDProjectile.h"
#include "PDAICharacter.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"
#include "Animation/AnimInstance.h"

UPDAstraComponent::UPDAstraComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SlottedAstras.SetNum(4);
}

void UPDAstraComponent::InitializeDefaultAstras()
{
    SlottedAstras.SetNum(4);

    auto MakeAstra = [this](const TCHAR* Id, const TCHAR* Name, const TCHAR* Mantra, EPDAstraElement Element,
        int32 ChapterReq, float EnergyCost, float Cooldown, float Damage, float Radius, const TCHAR* CounterId) -> UPDAstraData*
    {
        UPDAstraData* Data = NewObject<UPDAstraData>(this);
        Data->AstraId = FName(Id);
        Data->DisplayName = FText::FromString(Name);
        Data->MantraInvocation = FText::FromString(Mantra);
        Data->Element = Element;
        Data->RequiredChapter = ChapterReq;
        Data->DivineEnergyCost = EnergyCost;
        Data->CooldownSeconds = Cooldown;
        Data->BaseDamage = Damage;
        Data->AreaRadius = Radius;
        Data->CountersAstraId = FName(CounterId);
        Data->AllowedCharacters = { EPDCharacterIdentity::Rama, EPDCharacterIdentity::Lakshmana };
        return Data;
    };

    if (UnlockedAstras.IsEmpty())
    {
        UPDAstraData* Agneyastra = MakeAstra(TEXT("agneyastra"), TEXT("Agneyastra"),
            TEXT("Invoke Agni — Sacred Flame Arrow"), EPDAstraElement::Fire, 2, 30.f, 10.f, 95.f, 320.f, TEXT("varunastra"));
        UPDAstraData* Varunastra = MakeAstra(TEXT("varunastra"), TEXT("Varunastra"),
            TEXT("Invoke Varuna — Torrential Water Counter"), EPDAstraElement::Water, 2, 30.f, 10.f, 85.f, 360.f, TEXT("agneyastra"));
        UPDAstraData* Vayavyastra = MakeAstra(TEXT("vayavyastra"), TEXT("Vayavyastra"),
            TEXT("Invoke Vayu — Gale Force"), EPDAstraElement::Wind, 2, 28.f, 9.f, 75.f, 420.f, TEXT(""));
        UPDAstraData* Brahmastra = MakeAstra(TEXT("brahmastra"), TEXT("Brahmastra"),
            TEXT("Supreme Celestial Invocation"), EPDAstraElement::Supreme, 9, 85.f, 45.f, 260.f, 650.f, TEXT(""));
        Brahmastra->AllowedCharacters = { EPDCharacterIdentity::Rama };

        UnlockedAstras.Add(Agneyastra);
        UnlockedAstras.Add(Varunastra);
        UnlockedAstras.Add(Vayavyastra);
        UnlockedAstras.Add(Brahmastra);
        SlottedAstras[0] = Agneyastra;
        SlottedAstras[1] = Varunastra;
        SlottedAstras[2] = Vayavyastra;
        SlottedAstras[3] = Brahmastra;
    }
}

bool UPDAstraComponent::UnlockAstra(UPDAstraData* AstraData)
{
    if (!AstraData || AstraData->AstraId.IsNone()) return false;
    for (const TObjectPtr<UPDAstraData>& Existing : UnlockedAstras)
    {
        if (Existing && Existing->AstraId == AstraData->AstraId)
        {
            return false;
        }
    }
    UnlockedAstras.Add(AstraData);
    for (int32 Index = 0; Index < SlottedAstras.Num(); ++Index)
    {
        if (!SlottedAstras[Index])
        {
            SlottedAstras[Index] = AstraData;
            break;
        }
    }
    return true;
}

bool UPDAstraComponent::EquipAstraToSlot(FName AstraId, int32 SlotIndex)
{
    if (SlotIndex < 0 || SlotIndex >= 4) return false;
    SlottedAstras.SetNum(4);
    for (const TObjectPtr<UPDAstraData>& Candidate : UnlockedAstras)
    {
        if (Candidate && Candidate->AstraId == AstraId)
        {
            SlottedAstras[SlotIndex] = Candidate;
            return true;
        }
    }
    return false;
}

UPDAstraData* UPDAstraComponent::GetSlottedAstra(int32 SlotIndex) const
{
    return SlottedAstras.IsValidIndex(SlotIndex) ? SlottedAstras[SlotIndex].Get() : nullptr;
}

float UPDAstraComponent::GetSlotCooldownRemaining(int32 SlotIndex) const
{
    const UPDAstraData* Astra = GetSlottedAstra(SlotIndex);
    if (!Astra || !GetWorld()) return 0.f;
    const float* Expiry = CooldownExpiryByAstra.Find(Astra->AstraId);
    if (!Expiry) return 0.f;
    return FMath::Max(0.f, *Expiry - GetWorld()->GetTimeSeconds());
}

bool UPDAstraComponent::CanActivateAstraSlot(int32 SlotIndex) const
{
    const UPDAstraData* Astra = GetSlottedAstra(SlotIndex);
    const APDCharacter* OwnerChar = Cast<APDCharacter>(GetOwner());
    if (!Astra || !OwnerChar || !GetWorld()) return false;
    if (OwnerChar->CombatState != EPDCombatState::Idle) return false;
    if (GetSlotCooldownRemaining(SlotIndex) > 0.f) return false;
    if (OwnerChar->DivineEnergy < Astra->DivineEnergyCost) return false;
    if (!Astra->AllowedCharacters.IsEmpty() && !Astra->AllowedCharacters.Contains(OwnerChar->CharacterIdentity)) return false;
    if (OwnerChar->CurrentStoryChapter < Astra->RequiredChapter) return false;
    if (OwnerChar->CurrentStoryChapter == 2 && OwnerChar->CharacterIdentity == EPDCharacterIdentity::Rama)
    {
        const auto* Mode = GetWorld()->GetAuthGameMode<APDGameMode>();
        if (!Mode || !Mode->DefeatedBosses.Contains(TEXT("tataka"))) return false;
    }
    return true;
}

bool UPDAstraComponent::ActivateAstraSlot(int32 SlotIndex, const FVector& SpawnLocation, const FRotator& AimRotation)
{
    if (!CanActivateAstraSlot(SlotIndex)) return false;

    UPDAstraData* Astra = GetSlottedAstra(SlotIndex);
    APDCharacter* OwnerChar = Cast<APDCharacter>(GetOwner());
    UWorld* World = GetWorld();
    if (!Astra || !OwnerChar || !World) return false;

    OwnerChar->DivineEnergy = FMath::Max(0.f, OwnerChar->DivineEnergy - Astra->DivineEnergyCost);
    CooldownExpiryByAstra.Add(Astra->AstraId, World->GetTimeSeconds() + Astra->CooldownSeconds);

    if (!Astra->ActivationMontage.IsNull() && OwnerChar->GetMesh() && OwnerChar->GetMesh()->GetAnimInstance())
    {
        OwnerChar->GetMesh()->GetAnimInstance()->Montage_Play(Astra->ActivationMontage.LoadSynchronous());
    }

    if (!Astra->InvocationEffect.IsNull())
    {
        if (UNiagaraSystem* System = Astra->InvocationEffect.LoadSynchronous())
        {
            UNiagaraFunctionLibrary::SpawnSystemAtLocation(World, System, SpawnLocation, AimRotation);
        }
    }

    if (!Astra->InvocationSound.IsNull())
    {
        if (USoundBase* Sound = Astra->InvocationSound.LoadSynchronous())
        {
            UGameplayStatics::PlaySoundAtLocation(World, Sound, SpawnLocation);
        }
    }

    TSubclassOf<APDProjectile> ProjectileType = Astra->ProjectileClass ? Astra->ProjectileClass : TSubclassOf<APDProjectile>(APDProjectile::StaticClass());
    FActorSpawnParameters Params;
    Params.Owner = OwnerChar;
    Params.Instigator = OwnerChar;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    const EPDArrowType ElementArrow = Astra->Element == EPDAstraElement::Fire ? EPDArrowType::Agni
        : Astra->Element == EPDAstraElement::Water ? EPDArrowType::Varuna
        : Astra->Element == EPDAstraElement::Wind ? EPDArrowType::Vayu
        : EPDArrowType::Celestial;

    if (APDProjectile* Projectile = World->SpawnActor<APDProjectile>(ProjectileType, SpawnLocation, AimRotation, Params))
    {
        Projectile->SplashRadius = Astra->AreaRadius;
        Projectile->PoiseDamage = Astra->PoiseDamage;
        Projectile->InitializeProjectile(OwnerChar, Astra->BaseDamage, Astra->ProjectileSpeed, ElementArrow, true);
    }

    OnAstraActivated.Broadcast(Astra->AstraId, SlotIndex);
    return true;
}

TArray<FName> UPDAstraComponent::GetUnlockedAstraIds() const
{
    TArray<FName> Ids;
    for (const TObjectPtr<UPDAstraData>& Astra : UnlockedAstras)
    {
        if (Astra && !Astra->AstraId.IsNone())
        {
            Ids.Add(Astra->AstraId);
        }
    }
    return Ids;
}
