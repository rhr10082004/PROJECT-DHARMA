#include "PDProjectile.h"
#include "PDAICharacter.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

APDProjectile::APDProjectile()
{
    PrimaryActorTick.bCanEverTick = false;
    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("ProjectileCollision"));
    Collision->InitSphereRadius(8.f);
    Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Collision->OnComponentHit.AddDynamic(this, &APDProjectile::OnProjectileHit);
    SetRootComponent(Collision);

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->InitialSpeed = 2800.f;
    ProjectileMovement->MaxSpeed = 2800.f;
    ProjectileMovement->ProjectileGravityScale = .2f;
    InitialLifeSpan = 8.f;
}

void APDProjectile::InitializeProjectile(APawn* InInstigator, float InDamage, float InSpeed)
{
    SetInstigator(InInstigator);
    Collision->IgnoreActorWhenMoving(InInstigator, true);
    Damage = InDamage;
    ProjectileMovement->InitialSpeed = InSpeed;
    ProjectileMovement->MaxSpeed = InSpeed;
    ProjectileMovement->Velocity = GetActorForwardVector() * InSpeed;
}

void APDProjectile::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
    if (OtherActor && OtherActor != this && OtherActor != GetInstigator())
    {
        if (APDAICharacter* Enemy = Cast<APDAICharacter>(OtherActor))
            Enemy->ApplyEnemyDamage(Damage);
        Destroy();
    }
}
