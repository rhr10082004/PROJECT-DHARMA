#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "PDAICharacter.generated.h"

UENUM(BlueprintType)
enum class EPDAIState : uint8
{
    Idle, Patrol, Investigation, Pursuit, Attack, Defence, Stagger, Retreat, Death
};

UCLASS()
class PROJECTDHARMA_API APDAICharacter : public ACharacter
{
    GENERATED_BODY()
public:
    APDAICharacter();
    virtual void Tick(float DeltaSeconds) override;
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent) void ApplyEnemyDamage(float Damage);
    virtual void ApplyEnemyDamage_Implementation(float Damage);
    UFUNCTION(BlueprintCallable) void SetAIState(EPDAIState State);
    UFUNCTION(BlueprintImplementableEvent) void OnEnemyAttackTelegraph();
    UFUNCTION(BlueprintImplementableEvent) void OnEnemyAttackResolved();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) EPDAIState AIState = EPDAIState::Idle;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float EnemyHealth = 100.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float DetectionRadius = 1800.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float AttackRadius = 180.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float AttackDamage = 18.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float AttackWindup = .55f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float NextAttackTime = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) bool bAttackTelegraphing = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float StaggerRecoveryTime = 0.f;
protected:
    FTimerHandle AttackTimerHandle;
};
