#include "PDProjectile.h"
#include "PDGameMode.h"
#include "PDCharacter.h"
#include "PDAICharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"

APDProjectile::APDProjectile()
{
    PrimaryActorTick.bCanEverTick = false;

    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("ProjectileCollision"));
    Collision->InitSphereRadius(6.f);
    Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Collision->OnComponentHit.AddDynamic(this, &APDProjectile::OnProjectileHit);
    SetRootComponent(Collision);

    ArrowMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArrowMesh"));
    ArrowMesh->SetupAttachment(Collision);
    ArrowMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->InitialSpeed = 3000.f;
    ProjectileMovement->MaxSpeed = 6000.f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->ProjectileGravityScale = 0.18f;
    InitialLifeSpan = 8.f;
}

void APDProjectile::InitializeProjectile(APawn* InInstigator, float InDamage, float InSpeed, EPDArrowType InArrowType, bool bInCelestial)
{
    if (const auto* Archer = Cast<APDCharacter>(InInstigator); Archer && !ArrowMesh->GetStaticMesh())
    {
        if (auto* Mesh = Archer->RoyalArrow.Get())
        {
            ArrowMesh->SetStaticMesh(Mesh);
            // The pivot is the point. Align the imported shaft behind the collision centre.
            const FVector TailToPoint = -Mesh->GetBoundingBox().GetCenter();
            ArrowMesh->SetRelativeRotation(TailToPoint.Rotation().Quaternion().Inverse());
        }
    }
    SetInstigator(InInstigator);
    SetOwner(InInstigator);
    if (InInstigator)
    {
        Collision->IgnoreActorWhenMoving(InInstigator, true);
    }

    Damage = FMath::Max(1.f, InDamage);
    ArrowType = InArrowType;
    bIsCelestialAstra = bInCelestial;

    if (ArrowType == EPDArrowType::Agni || ArrowType == EPDArrowType::Celestial)
    {
        SplashRadius = FMath::Max(SplashRadius, 220.f);
    }
    else if (ArrowType == EPDArrowType::Piercing)
    {
        PoiseDamage *= 1.5f;
    }

    if (ProjectileMovement)
    {
        const float ClampedSpeed = FMath::Max(400.f, InSpeed);
        ProjectileMovement->InitialSpeed = ClampedSpeed;
        ProjectileMovement->MaxSpeed = FMath::Max(ProjectileMovement->MaxSpeed, ClampedSpeed);
        ProjectileMovement->Velocity = GetActorForwardVector() * ClampedSpeed;
        ProjectileMovement->UpdateComponentVelocity();
    }

    if (!TrailEffect.IsNull() && GetWorld())
    {
        if (UNiagaraSystem* Trail = TrailEffect.LoadSynchronous())
        {
            UNiagaraFunctionLibrary::SpawnSystemAttached(Trail, Collision, NAME_None, FVector::ZeroVector,
                FRotator::ZeroRotator, EAttachLocation::KeepRelativeOffset, true);
        }
    }
}

void APDProjectile::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
    if (!OtherActor || OtherActor == this || OtherActor == GetInstigator())
    {
        return;
    }

    if (APDCharacter* Player = Cast<APDCharacter>(GetInstigator()))
    {
        if (auto* Mode = GetWorld()->GetAuthGameMode<APDGameMode>())
        {
            Mode->TryRoyalScene(Player, OtherActor);
        }
    }
    if (APDAICharacter* Enemy = Cast<APDAICharacter>(OtherActor))
    {
        const bool bHeadshot = Hit.BoneName.ToString().Contains(TEXT("head"), ESearchCase::IgnoreCase)
            || Hit.BoneName.ToString().Contains(TEXT("neck"), ESearchCase::IgnoreCase);
        const float FinalDamage = bHeadshot ? Damage * HeadshotMultiplier : Damage;
        Enemy->ApplyCombatDamage(FinalDamage, PoiseDamage * (bHeadshot ? 1.4f : 1.f), GetInstigator(), Hit.ImpactPoint, true);
    }

    if (SplashRadius > 0.f)
    {
        ApplyAreaDamage(Hit.ImpactPoint, OtherActor);
    }

    if (!ImpactEffect.IsNull() && GetWorld())
    {
        if (UNiagaraSystem* Burst = ImpactEffect.LoadSynchronous())
        {
            UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), Burst, Hit.ImpactPoint, Hit.ImpactNormal.Rotation());
        }
    }

    if (!ImpactSound.IsNull() && GetWorld())
    {
        if (USoundBase* Sound = ImpactSound.LoadSynchronous())
        {
            UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sound, Hit.ImpactPoint);
        }
    }

    Destroy();
}

void APDProjectile::ApplyAreaDamage(const FVector& Origin, AActor* DirectHitActor)
{
    if (!GetWorld()) return;

    const float RadiusSq = FMath::Square(SplashRadius);
    for (TActorIterator<APDAICharacter> It(GetWorld()); It; ++It)
    {
        APDAICharacter* Candidate = *It;
        if (!IsValid(Candidate) || Candidate == DirectHitActor || Candidate->EnemyHealth <= 0.f)
        {
            continue;
        }
        const float DistSq = FVector::DistSquared(Origin, Candidate->GetActorLocation());
        if (DistSq <= RadiusSq)
        {
            const float Falloff = 1.f - FMath::Sqrt(DistSq) / FMath::Max(1.f, SplashRadius);
            Candidate->ApplyCombatDamage(Damage * 0.65f * Falloff, PoiseDamage * 0.7f, GetInstigator(), Candidate->GetActorLocation(), true);
        }
    }
}
