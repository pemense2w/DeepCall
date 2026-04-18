// Watcher.h - 窥视者敌人
#pragma once

#include "CoreMinimal.h"
#include "Enemies/Base/EnemyBase.h"
#include "Watcher.generated.h"

class ADeepCallCharacter;

UENUM(BlueprintType)
enum class EWatcherState : uint8
{
    Dormant, Active, Watching
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWatcherStateChanged, AWatcher*, Watcher, EWatcherState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerGaze, AWatcher*, Watcher, bool, bIsLooking);

UCLASS()
class DEEPCALL_API AWatcher : public AEnemyBase
{
    GENERATED_BODY()

public:
    AWatcher();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Watcher|Config")
    float ActivationRange = 3000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Watcher|Config")
    float GazeAngleThreshold = 30.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Watcher|Config")
    float SanityDrainPerSecond = 10.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Watcher|Config")
    float RotationSpeed = 30.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Watcher|State")
    EWatcherState CurrentWatcherState = EWatcherState::Dormant;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Watcher|State")
    bool bIsPlayerLookingAtMe = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Watcher|Audio")
    USoundBase* WatchingSound;

    UFUNCTION(BlueprintPure, Category = "Watcher")
    bool IsPlayerInRange() const;

    UFUNCTION(BlueprintPure, Category = "Watcher")
    float GetSanityDrainRate() const;

    UPROPERTY(BlueprintAssignable, Category = "Watcher|Event")
    FOnWatcherStateChanged OnWatcherStateChanged;

    UPROPERTY(BlueprintAssignable, Category = "Watcher|Event")
    FOnPlayerGaze OnPlayerGaze;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Watcher")
    void TransitionToState(EWatcherState NewState);

    UFUNCTION(BlueprintNativeEvent, Category = "Watcher")
    void OnStateEnter(EWatcherState State);
    virtual void OnStateEnter_Implementation(EWatcherState State);

    UFUNCTION(BlueprintCallable, Category = "Watcher")
    bool CalculatePlayerGaze();

    UFUNCTION(BlueprintCallable, Category = "Watcher")
    void DrainSanity(float DeltaTime);

    UFUNCTION(BlueprintNativeEvent, Category = "Watcher")
    void OnSanityDrainStart();
    virtual void OnSanityDrainStart_Implementation();

    UFUNCTION(BlueprintCallable, Category = "Watcher")
    void CheckPlayerRange();

    UFUNCTION(BlueprintCallable, Category = "Watcher")
    void UpdateRotation(float DeltaTime);

private:
    TWeakObjectPtr<ADeepCallCharacter> CachedPlayer;
    FRotator InitialRotation;
    float CurrentGazeAngle = 0.0f;
};
