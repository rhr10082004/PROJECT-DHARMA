#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDCombatTypes.h"
#include "PDProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;
class UNiagaraSystem;
class USoundBase;

UCLASS()
class PROJECTDHARMA_API APDProjectile : public AActor
{
    GENERATED_BODY()

public:
    APDProjectile();

    UFUNCTION(BlueprintCallable, Category = "Projectile")
    void InitializeProjectile(APawn* InInstigator, float InDamage, float InSpeed, EPDArrowType InArrowType = EPDArrowType::Standard, bool bInCelestial = false);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components") TObjectPtr<USphereComponent> Collision;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components") TObjectPtr<UStaticMeshComponent> ArrowMesh;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components") TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile") float Damage = 35.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile") float PoiseDamage = 20.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile") float HeadshotMultiplier = 1.65f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile") float SplashRadius = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile") EPDArrowType ArrowType = EPDArrowType::Standard;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile") bool bIsCelestialAstra = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX") TSoftObjectPtr<UNiagaraSystem> TrailEffect;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX") TSoftObjectPtr<UNiagaraSystem> ImpactEffect;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio") TSoftObjectPtr<USoundBase> ImpactSound;

protected:
    UFUNCTION()
    void OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

    void ApplyAreaDamage(const FVector& Origin, AActor* DirectHitActor);
};
