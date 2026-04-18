// WeaponBase.h
// 武器基类 - 所有武器的抽象基类

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpec.h"
#include "Components/ActorComponent.h"
#include "WeaponBase.generated.h"

// 前向声明
class ADeepCallCharacter;
class UAbilitySystemComponent;
class UGameplayAbility;

// 武器类型枚举
UENUM(BlueprintType)
enum class EWeaponType : uint8
{
    None    UMETA(DisplayName = "None"),
    Revolver    UMETA(DisplayName = "Revolver"),
    Shotgun     UMETA(DisplayName = "Shotgun"),
    Rifle       UMETA(DisplayName = "Rifle"),
    FlareGun    UMETA(DisplayName = "Flare Gun")
};

// 武器状态枚举
UENUM(BlueprintType)
enum class EWeaponState : uint8
{
    Idle        UMETA(DisplayName = "Idle"),
    Firing      UMETA(DisplayName = "Firing"),
    Reloading   UMETA(DisplayName = "Reloading"),
    Equipping   UMETA(DisplayName = "Equipping"),
    Unequipping UMETA(DisplayName = "Unequipping")
};

// 武器数据资产
UCLASS(BlueprintType, Blueprintable)
class UWeaponDataAsset : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    EWeaponType WeaponType = EWeaponType::None;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammo")
    int32 MagazineSize = 6;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage")
    float BaseDamage = 25.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FireRate")
    float FireRate = 120.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Range")
    float EffectiveRange = 5000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage")
    float HeadshotMultiplier = 2.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Reload")
    float ReloadTime = 2.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recoil")
    float RecoilVertical = 0.3f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recoil")
    float RecoilHorizontal = 0.1f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recoil")
    float RecoilRecoverySpeed = 3.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spread")
    float BaseSpread = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spread")
    float MaxSpread = 2.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
    USoundBase* FireSound;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
    USoundBase* ReloadSound;
};

// 武器事件委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponFire);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponHit, const FHitResult&, Hit);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReloadComplete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAmmoEmpty);

UCLASS( ClassGroup=(DeepCall), meta=(BlueprintSpawnableComponent) )
class DEEPCALL_API UWeaponBase : public UActorComponent
{
    GENERATED_BODY()

public:
    UWeaponBase();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual void InitializeComponent() override;
    virtual void UninitializeComponent() override;

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void Equip();
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void Unequip();
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void Fire();
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void StopFire();
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void Reload();
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void CancelReload();

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetCurrentAmmo() const { return CurrentAmmo; }
    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetMaxAmmo() const;
    UFUNCTION(BlueprintPure, Category = "Weapon")
    bool CanFire() const;
    UFUNCTION(BlueprintPure, Category = "Weapon")
    bool IsReloading() const { return CurrentState == EWeaponState::Reloading; }
    UFUNCTION(BlueprintPure, Category = "Weapon")
    EWeaponType GetWeaponType() const;
    UFUNCTION(BlueprintPure, Category = "Weapon")
    UWeaponDataAsset* GetWeaponData() const { return WeaponData; }

    UFUNCTION(BlueprintImplementableEvent, Category = "Weapon")
    void PlayFireEffects();
    UFUNCTION(BlueprintImplementableEvent, Category = "Weapon")
    void PlayHitEffects(const FHitResult& Hit);
    UFUNCTION(BlueprintImplementableEvent, Category = "Weapon")
    void ApplyRecoil();
    UFUNCTION(BlueprintImplementableEvent, Category = "Weapon")
    void PlayReloadEffects();

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    TObjectPtr<UWeaponDataAsset> WeaponData;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Weapon")
    EWeaponState CurrentState = EWeaponState::Idle;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Ammo")
    int32 CurrentAmmo = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Recoil")
    float CurrentRecoilAccumulation = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Spread")
    float CurrentSpreadAccumulation = 0.0f;

    float LastFireTime = 0.0f;
    FTimerHandle ReloadTimerHandle;
    FTimerHandle FireRateTimerHandle;

    UPROPERTY()
    TWeakObjectPtr<ADeepCallCharacter> OwnerCharacter;
    UPROPERTY()
    TWeakObjectPtr<UAbilitySystemComponent> OwnerASC;

    FGameplayAbilitySpecHandle FireAbilityHandle;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Trace")
    TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Trace")
    bool bDrawDebugTraces = false;

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual bool PerformTrace(FVector& OutHitLocation, FVector& OutHitNormal);
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void ApplyDamage(const FHitResult& Hit, float Damage, float HeadshotMultiplier);
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void ConsumeAmmo(int32 Amount = 1);
    UFUNCTION(BlueprintPure, Category = "Weapon")
    bool IsFireRateReady() const;
    UFUNCTION(BlueprintPure, Category = "Weapon")
    FVector GetCurrentSpreadOffset() const;
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void UpdateRecoilAccumulation();
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void RecoverRecoil(float DeltaTime);
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void SetWeaponState(EWeaponState NewState);
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void CompleteReload();
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void AbortReload();

    virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    FVector GetMuzzleLocation() const;
    FRotator GetMuzzleRotation() const;

public:
    UPROPERTY(BlueprintAssignable, Category = "Weapon")
    FOnWeaponFire OnWeaponFire;
    UPROPERTY(BlueprintAssignable, Category = "Weapon")
    FOnWeaponHit OnWeaponHit;
    UPROPERTY(BlueprintAssignable, Category = "Weapon")
    FOnReloadComplete OnReloadComplete;
    UPROPERTY(BlueprintAssignable, Category = "Weapon")
    FOnAmmoEmpty OnAmmoEmpty;

protected:
    bool bIsFiring = false;
};
