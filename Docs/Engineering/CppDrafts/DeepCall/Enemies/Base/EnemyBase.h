// EnemyBase.h
// 敌人基类

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyBase.generated.h"

class UBehaviorTree;
class UAIPerceptionComponent;

UENUM(BlueprintType)
enum class EEnemyState : uint8
{
    Idle, Patrol, Alert, Chase, Attack, Stagger, Dead
};

UENUM(BlueprintType)
enum class EEnemyType : uint8
{
    Wanderer, Watcher, Chaser, Mimic
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEnemyHealthChanged, AEnemyBase*, Enemy, float, OldHealth, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyDeath, AEnemyBase*, Enemy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyStateChanged, AEnemyBase*, Enemy, EEnemyState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyAttack, AEnemyBase*, Enemy, AActor*, Target);

UCLASS()
class DEEPCALL_API AEnemyBase : public ACharacter
{
    GENERATED_BODY()

public:
    AEnemyBase();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Enemy")
    EEnemyType EnemyType = EEnemyType::Wanderer;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Stats")
    float MaxHealth = 50.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "DeepCall|Stats")
    float CurrentHealth = 50.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Stats")
    float Damage = 10.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Stats")
    float AttackRange = 150.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Stats")
    float AttackInterval = 1.5f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Movement")
    float WalkSpeed = 250.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Movement")
    float ChaseSpeed = 400.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|AI")
    TObjectPtr<UBehaviorTree> BehaviorTree;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|AI")
    TObjectPtr<UAIPerceptionComponent> AIPerception;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Sense")
    float SightDistance = 1500.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Sense")
    float SightAngle = 120.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "DeepCall|State")
    EEnemyState CurrentState = EEnemyState::Idle;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "DeepCall|State")
    bool bIsDead = false;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "DeepCall|State")
    AActor* CurrentTarget = nullptr;

    UFUNCTION(BlueprintPure, Category = "DeepCall|Enemy")
    float GetHealthPercent() const;

    UFUNCTION(BlueprintPure, Category = "DeepCall|Enemy")
    bool IsAlive() const { return !bIsDead && CurrentHealth > 0.0f; }

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Enemy")
    virtual void TakeDamage(float Damage, AActor* DamageCauser);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Enemy")
    virtual void ApplyStagger(float Duration);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Enemy")
    virtual void Attack(AActor* Target);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Enemy")
    void SetState(EEnemyState NewState);

    UPROPERTY(BlueprintAssignable, Category = "DeepCall|Event")
    FOnEnemyHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "DeepCall|Event")
    FOnEnemyDeath OnDeath;

    UPROPERTY(BlueprintAssignable, Category = "DeepCall|Event")
    FOnEnemyStateChanged OnStateChanged;

    UPROPERTY(BlueprintAssignable, Category = "DeepCall|Event")
    FOnEnemyAttack OnAttack;

protected:
    virtual void BeginPlay() override;
    virtual void PossessedBy(AController* NewController) override;

    UFUNCTION()
    virtual void OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Damage")
    virtual void HandleDeath();

    UFUNCTION(BlueprintImplementableEvent, Category = "DeepCall|Damage")
    void PlayDeathEffect();

    UFUNCTION(BlueprintImplementableEvent, Category = "DeepCall|Damage")
    void PlayHitEffect(float DamageAmount);

    UFUNCTION(BlueprintImplementableEvent, Category = "DeepCall|Damage")
    void PlayAttackEffect();

    void ConfigurePerceptionSystem();

    FTimerHandle AttackTimerHandle;
    float StaggerTimeRemaining = 0.0f;
    FTimerHandle StaggerTimerHandle;
};
