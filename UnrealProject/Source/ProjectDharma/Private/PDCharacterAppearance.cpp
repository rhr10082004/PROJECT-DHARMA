#include "PDCharacter.h"
#include "PDCharacterRoster.h"
#include "PDCompanionCharacter.h"
#include "Animation/AnimClassInterface.h"
#include "Animation/AnimInstance.h"
#include "Animation/Skeleton.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/AssetManager.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StreamableManager.h"

namespace
{
void LoadAppearance(ACharacter* Actor, const UPDCharacterRoster* Roster, EPDCharacterIdentity Identity,
    ERamaAppearanceStage Stage, TFunction<bool()> StillCurrent)
{
    if (!Roster) return;
    const auto* Member = Roster->FindAppearance(Identity, Stage);
    if (!Member || Member->Body.IsNull() || Member->Animation.IsNull())
    {
        UE_LOG(LogTemp, Warning, TEXT("No complete character assets for %s"), *Actor->GetName());
        return;
    }

    const FPDCastMember CastMember = *Member;
    TArray<FSoftObjectPath> Paths{CastMember.Body.ToSoftObjectPath(), CastMember.Animation.ToSoftObjectPath()};
    UAssetManager::GetStreamableManager().RequestAsyncLoad(Paths,
        FStreamableDelegate::CreateWeakLambda(Actor, [Actor, StillCurrent, CastMember]()
        {
            // An earlier chapter load must never overwrite a more recent character switch.
            if (!StillCurrent() || !Actor->GetMesh()) return;
            USkeletalMesh* Body = CastMember.Body.Get();
            UClass* Animation = CastMember.Animation.Get();
            const auto* Interface = Animation ? IAnimClassInterface::GetFromClass(Animation) : nullptr;
            const USkeleton* Skeleton = Interface ? Interface->GetTargetSkeleton() : nullptr;
            if (!Body || !Animation || !Animation->IsChildOf(UAnimInstance::StaticClass()) ||
                !Skeleton || !Skeleton->IsCompatibleMesh(Body))
            {
                UE_LOG(LogTemp, Error, TEXT("Missing or incompatible skeletal assets for %s"), *Actor->GetName());
                return;
            }
            Actor->GetMesh()->SetRelativeTransform(CastMember.MeshTransform);
            Actor->GetMesh()->SetSkeletalMesh(Body, true);
            Actor->GetMesh()->SetAnimInstanceClass(Animation);
        }));
}
}

void APDCharacter::RefreshAppearance()
{
    const uint32 Ticket = ++AppearanceRequest;
    if (!Roster)
    {
        Roster = LoadObject<UPDCharacterRoster>(nullptr, TEXT("/Game/Dharma/Characters/DA_Roster.DA_Roster"));
    }
    LoadAppearance(this, Roster.Get(), CharacterIdentity, RamaAppearanceStage,
        [this, Ticket]{ return Ticket == AppearanceRequest; });
}

void APDCompanionCharacter::BeginPlay()
{
    Super::BeginPlay();
    const auto* CastList = LoadObject<UPDCharacterRoster>(nullptr, TEXT("/Game/Dharma/Characters/DA_Roster.DA_Roster"));
    const auto Identity = CompanionIdentity;
    LoadAppearance(this, CastList, Identity, AppearanceStage,
        [this, Identity]{ return Identity == CompanionIdentity; });
}
