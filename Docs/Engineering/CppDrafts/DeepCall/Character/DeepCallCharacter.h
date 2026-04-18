// DeepCallCharacter.h
// 第一人称角色 - 使用GAS作为核心能力系统

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilities/GameplayAbility.h"
#include "GameplayTags.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "DeepCallCharacter.generated.h"

class UAbilitySystemComponent;
class UDeepCallAttributeSet;
class UWeaponBase;

UENUM(BlueprintType)
enum class EPlayerMovementState : uint8
{
    Normal      UMETA(DisplayName = "Normal"),
    Walking     UMETA(DisplayName = "Walking"),
    Sprinting   UMETA(DisplayName = "Sprinting"),
    Crouching   UMETA(DisplayName = "Crouching"),
    Dead        UMETA(DisplayName = "Dead")
};

UENUM(BlueprintType)
enum class ECameraMode : uint8
{
    FirstPerson    UMETA(DisplayName = "First Person"),
    ThirdPerson    UMETA(DisplayName = "Third Person")
};

UCLASS()
class DEEPCALL_API ADeepCallCharacter : public ACharacter, public IAbilitySystemInterface
{
    GENERATED_BODY()

public:
    ADeepCallCharacter();

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
    UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "DeepCall")
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

    UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "DeepCall", Replicated)
    TObjectPtr<UDeepCallAttributeSet> AttributeSet;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "DeepCall|State")
    EPlayerMovementState MovementState = EPlayerMovementState::Normal;

    UPROPERTY(BlueprintReadOnly, Category = "DeepCall|State")
    bool bIsSprinting = false;

    UPROPERTY(BlueprintReadOnly, Category = "DeepCall|State")
    bool bIsADS = false;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "DeepCall|Weapon")
    TObjectPtr<UWeaponBase> CurrentWeapon;

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Movement")
    float WalkSpeed = 300.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Movement")
    float RunSpeed = 600.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DeepCall|Movement")
    float SprintSpeed = 800.0f;

    UFUNCTION(BlueprintPure, Category = "DeepCall|Character")
    float GetHealth() const;

    UFUNCTION(BlueprintPure, Category = "DeepCall|Character")
    float GetMaxHealth() const;

    UFUNCTION(BlueprintPure, Category = "DeepCall|Character")
    float GetSanity() const;

    UFUNCTION(BlueprintPure, Category = "DeepCall|Character")
    float GetMaxSanity() const;

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Character")
    void AddSanity(float Amount);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Character")
    void RemoveSanity(float Amount);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Weapon")
    void EquipWeapon(TSubclassOf<UWeaponBase> WeaponClass);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Weapon")
    void FireWeapon();

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Weapon")
    void StopFireWeapon();

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Weapon")
    void ReloadWeapon();

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Movement")
    void StartSprint();

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Movement")
    void StopSprint();

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Movement")
    void StartADS();

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Movement")
    void StopADS();

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Abilities")
    void GrantAbility(TSubclassOf<UGameplayAbility> AbilityClass);

    UFUNCTION(BlueprintCallable, Category = "DeepCall|Abilities")
    bool HasAbility(TSubclassOf<UGameplayAbility> AbilityClass) const;

protected:
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
    virtual void BeginPlay() override;
    virtual void PossessedBy(AController* NewController) override;
    virtual void OnRep_PlayerState() override;

    void Input_Move(const FInputActionValue& Value);
    void Input_Look(const FInputActionValue& Value);
    void Input_Jump(const FInputActionValue& Value);
    void Input_Sprint(const FInputActionValue& Value);
    void Input_Fire(const FInputActionValue& Value);
    void Input_Reload(const FInputActionValue& Value);

    void InitializeAttributes();
    void InitializeAbilities();
    void UpdateMovementState();
    void UpdateCameraFOV(float TargetFOV);

    float NormalFOV = 90.0f;
    float ADSFOV = 60.0f;
};
