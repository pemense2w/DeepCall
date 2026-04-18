// DeepCallAttributeSet.h
// GAS属性集 - 包含所有游戏属性及其复制逻辑

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "GameplayEffectTypes.h"
#include "DeepCallAttributeSet.generated.h"

// 前向声明
class UAbilitySystemComponent;

/**
 * 属性复制通知宏
 * 使用方法: GAMEPLAYATTRIBUTE_REPNOTIFY(ClassName, PropertyName)
 */
#define GAMEPLAYATTRIBUTE_REPNOTIFY-Stub(ClassName, PropertyName) \
    if (PropertyName.GetCurrentValue() != PropertyName.GetBaseValue()) \
    { \
        OnRep_##PropertyName(PropertyName.GetBaseValue()); \
    }

/**
 * 属性访问器宏
 * 在头文件中声明，在cpp中实现
 */
#define ATTRIBUTE_ACCESSORS-Stub(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_GETTER(ClassName, PropertyName) \
    { \
        return PropertyName; \
    } \
    GAMEPLAYATTRIBUTE_SETTER(ClassName, PropertyName) \
    { \
        FGameplayAttribute Attribute = PropertyName; \
        ASC->SetNumericAttributeBase(Attribute, NewValue); \
    }

UCLASS()
class DEEPCALL_API UDeepCallAttributeSet : public UAttributeSet
{
    GENERATED_BODY()

public:
    // ========================
    // 构造函数
    // ========================
    UDeepCallAttributeSet();

    // ========================
    // UAttributeSet Override
    // ========================
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
    virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
    virtual void PostGameplayEffectExecute(const FGameplayEffectCustomExecutionOutput& Output) override;

    // ========================
    // 生命值属性
    // ========================
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Health")
    FGameplayAttributeData Health;

    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Health")
    FGameplayAttributeData MaxHealth;

    // 生命值回复
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Health")
    FGameplayAttributeData HealthRegenRate;

    // ========================
    // 理智值属性 (核心系统)
    // ========================
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Sanity")
    FGameplayAttributeData Sanity;

    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Sanity")
    FGameplayAttributeData MaxSanity;

    // 理智回复速率
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Sanity")
    FGameplayAttributeData SanityRegenRate;

    // 窥视者注视时额外消耗倍率
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Sanity")
    FGameplayAttributeData WatcherDrainMultiplier;

    // ========================
    // 弹药属性
    // ========================
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Ammo")
    FGameplayAttributeData CurrentAmmo;

    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Ammo")
    FGameplayAttributeData MaxAmmo;

    // 弹药补充 (弹药包)
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Ammo")
    FGameplayAttributeData AmmoPickupAmount;

    // ========================
    // 武器相关属性
    // ========================
    // 后坐力累积 (连续射击惩罚)
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Weapon")
    FGameplayAttributeData RecoilAccumulation;

    // 散布累积
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Weapon")
    FGameplayAttributeData SpreadAccumulation;

    // ========================
    // 伤害属性 (用于GE计算)
    // ========================
    // 物理伤害加成
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Damage")
    FGameplayAttributeData PhysicalDamageBonus;

    // 理智伤害加成
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Damage")
    FGameplayAttributeData SanityDamageBonus;

    // ========================
    // 移动属性
    // ========================
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "DeepCall|Movement")
    FGameplayAttributeData MovementSpeedMultiplier;

    // ========================
    // 属性访问器 (GAS标准实现)
    // ========================

    // Health
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, Health)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, MaxHealth)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, HealthRegenRate)

    // Sanity
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, Sanity)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, MaxSanity)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, SanityRegenRate)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, WatcherDrainMultiplier)

    // Ammo
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, CurrentAmmo)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, MaxAmmo)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, AmmoPickupAmount)

    // Weapon
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, RecoilAccumulation)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, SpreadAccumulation)

    // Damage
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, PhysicalDamageBonus)
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, SanityDamageBonus)

    // Movement
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, MovementSpeedMultiplier)

protected:
    // ========================
    // 复制通知回调
    // ========================
    UFUNCTION()
    virtual void OnRep_Health(const FGameplayAttributeData& OldValue);

    UFUNCTION()
    virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

    UFUNCTION()
    virtual void OnRep_Sanity(const FGameplayAttributeData& OldValue);

    UFUNCTION()
    virtual void OnRep_MaxSanity(const FGameplayAttributeData& OldValue);

    UFUNCTION()
    virtual void OnRep_CurrentAmmo(const FGameplayAttributeData& OldValue);

    // ========================
    // 辅助方法
    // ========================
    // 获取ASC指针 (用于访问器)
    UAbilitySystemComponent* GetOwningAbilitySystemComponent() const;

    // 边界检查
    void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;

    // 理智崩溃检测
    bool CheckSanityCollapse(float OldSanity, float NewSanity);

    // 伤害处理后回调
    void HandleDamagePostExecute(const FGameplayEffectSpec& Spec, float Damage);

    // 治疗处理后回调
    void HandleHealingPostExecute(const FGameplayEffectSpec& Spec, float Healing);
};
