#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "PDCombatTypes.h"
#include "PDAICharacter.generated.h"

class APDProjectile;

UENUM(BlueprintType)
enum class EPDAIState : uint8
{
    Idle,
    Patrol,
    Investigation,
    Pursuit,
    Flank,
    Attack,
    Defence,
    Stagger,
    Retreat,
    Death
};

UENUM(BlueprintType)
enum class EPDEnemyArchetype : uint8
{
    RakshasaWarrior,
    RakshasaArcher,
    ShieldGuard,
    SpearWarrior,
    HeavyWarrior,
    EliteCommander,
    SupernaturalCreature,
    MythologicalBeast
};

UCLASS()
class PROJECTDHARMA_API APDAICharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APDAICharacter();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Combat")
    void ApplyEnemyDamage(float Damage);
    virtual void ApplyEnemyDamage_Implementation(float Damage);

    UFUNCTION(BlueprintCallable, Category = "Combat")
    virtual FPDCombatHitInfo ApplyCombatDamage(float Damage, float InPoiseDamage, AActor* Source, const FVector& HitPoint, bool bIsRanged);

    UFUNCTION(BlueprintCallable, Category = "AI") void SetAIState(EPDAIState State);
    UFUNCTION(BlueprintPure, Category = "AI") bool HasLineOfSightToActor(const AActor* Target) const;

    UFUNCTION(BlueprintImplementableEvent, Category = "AI") void OnEnemyAttackTelegraph();
    UFUNCTION(BlueprintImplementableEvent, Category = "AI") void OnEnemyAttackResolved();
    UFUNCTION(BlueprintImplementableEvent, Category = "AI") void OnEnemyGuardBroken();
    UFUNCTION(BlueprintImplementableEvent, Category = "AI") void OnEnemyDefeated();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") FText EnemyDisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity") EPDEnemyArchetype Archetype = EPDEnemyArchetype::RakshasaWarrior;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI") EPDAIState AIState = EPDAIState::Idle;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats") float EnemyMaxHealth = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float EnemyHealth = 100.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats") float MaxPoise = 50.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats") float CurrentPoise = 50.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats") int32 ExperienceReward = 35;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") float DetectionRadius = 1800.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") float AttackRadius = 185.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") float PreferredCombatDistance = 150.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") float AttackDamage = 18.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") float AttackWindup = 0.55f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") float AttackCooldown = 1.35f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") bool bCanBlockFrontalAttacks = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") TSubclassOf<APDProjectile> RangedProjectileClass;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI") TArray<FVector> PatrolWaypoints;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI") float NextAttackTime = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI") bool bAttackTelegraphing = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI") float StaggerRecoveryTime = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI") bool bExposedToFinisher = false;

protected:
    virtual bool TickEncounter(float) { return false; }
    void ExecuteMeleeOrRangedStrike(APawn* TargetPawn);
    void AdvancePatrol();

    FTimerHandle AttackTimerHandle;
    int32 CurrentPatrolIndex = 0;
    float PoiseRegenAllowedAt = 0.f;
    bool bRewardsGranted = false;
};
