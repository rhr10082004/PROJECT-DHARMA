#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class PROJECTDHARMA_API APDProjectile : public AActor
{
    GENERATED_BODY()

public:
    APDProjectile();
    void InitializeProjectile(APawn* InInstigator, float InDamage, float InSpeed);

protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Collision;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
    UPROPERTY(EditAnywhere) float Damage = 35.f;
    UFUNCTION() void OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);
};
