// DeepCallAttributeSet.cpp
// GAS属性集实现

#include "GAS/Attributes/DeepCallAttributeSet.h"
#include "GameplayAbilitiesModule.h"
#include "AbilitySystemComponent.h"
#include "DeepCall/Core/DeepCallGameplayConstants.h"

UDeepCallAttributeSet::UDeepCallAttributeSet()
{
    // 初始化默认值
    Health.SetBaseValue(DeepCall::Constants::DefaultHealth);
    Health.SetCurrentValue(DeepCall::Constants::DefaultHealth);
    MaxHealth.SetBaseValue(DeepCall::Constants::DefaultMaxHealth);
    MaxHealth.SetCurrentValue(DeepCall::Constants::DefaultMaxHealth);
    HealthRegenRate.SetBaseValue(0.0f);
    HealthRegenRate.SetCurrentValue(0.0f);

    Sanity.SetBaseValue(DeepCall::Constants::DefaultSanity);
    Sanity.SetCurrentValue(DeepCall::Constants::DefaultSanity);
    MaxSanity.SetBaseValue(DeepCall::Constants::DefaultMaxSanity);
    MaxSanity.SetCurrentValue(DeepCall::Constants::DefaultMaxSanity);
    SanityRegenRate.SetBaseValue(1.0f);  // 每秒回复1点
    SanityRegenRate.SetCurrentValue(1.0f);
    WatcherDrainMultiplier.SetBaseValue(1.0f);
    WatcherDrainMultiplier.SetCurrentValue(1.0f);

    CurrentAmmo.SetBaseValue(0.0f);
    CurrentAmmo.SetCurrentValue(0.0f);
    MaxAmmo.SetBaseValue(0.0f);
    MaxAmmo.SetCurrentValue(0.0f);
    AmmoPickupAmount.SetBaseValue(0.0f);
    AmmoPickupAmount.SetCurrentValue(0.0f);

    RecoilAccumulation.SetBaseValue(0.0f);
    RecoilAccumulation.SetCurrentValue(0.0f);
    SpreadAccumulation.SetBaseValue(0.0f);
    SpreadAccumulation.SetCurrentValue(0.0f);

    PhysicalDamageBonus.SetBaseValue(1.0f);  // 100%基础伤害
    PhysicalDamageBonus.SetCurrentValue(1.0f);
    SanityDamageBonus.SetBaseValue(1.0f);
    SanityDamageBonus.SetCurrentValue(1.0f);

    MovementSpeedMultiplier.SetBaseValue(1.0f);
    MovementSpeedMultiplier.SetCurrentValue(1.0f);
}

void UDeepCallAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    // 复制所有属性
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, Health, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, HealthRegenRate, COND_None, REPNOTIFY_Always);

    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, Sanity, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, MaxSanity, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, SanityRegenRate, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, WatcherDrainMultiplier, COND_None, REPNOTIFY_Always);

    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, CurrentAmmo, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, MaxAmmo, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, AmmoPickupAmount, COND_None, REPNOTIFY_Always);

    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, RecoilAccumulation, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, SpreadAccumulation, COND_None, REPNOTIFY_Always);

    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, PhysicalDamageBonus, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, SanityDamageBonus, COND_None, REPNOTIFY_Always);

    DOREPLIFETIME_CONDITION_NOTIFY(UDeepCallAttributeSet, MovementSpeedMultiplier, COND_None, REPNOTIFY_Always);
}

void UDeepCallAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
    Super::PreAttributeChange(Attribute, NewValue);

    // 边界检查
    ClampAttribute(Attribute, NewValue);
}

void UDeepCallAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
    Super::PostAttributeChange(Attribute, OldValue, NewValue);

    // 理智崩溃检测
    if (Attribute.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Sanity"))))
    {
        CheckSanityCollapse(OldValue, NewValue);
    }
}

void UDeepCallAttributeSet::PostGameplayEffectExecute(const FGameplayEffectCustomExecutionOutput& Output)
{
    Super::PostGameplayEffectExecute(Output);

    // 处理伤害执行
    const FGameplayEffectSpec& Spec = Output.GetOwningSpec();
    const FGameplayTagContainer& AssetTags = Spec.CapturedSourceTags.GetAggregatedTags();

    // 检查是否有伤害标签
    if (AssetTags.HasTag(FGameplayTag::RequestGameplayTag(FName("Damage.Physical"))))
    {
        float Damage = Output.GetOutputVariableValue_Magnitude(FGameplayEffectCustomExecutionOutput::OutputVariable::Damage);
        HandleDamagePostExecute(Spec, Damage);
    }
    else if (AssetTags.HasTag(FGameplayTag::RequestGameplayTag(FName("Damage.Sanity"))))
    {
        float SanityDamage = Output.GetOutputVariableValue_Magnitude(FGameplayEffectCustomExecutionOutput::OutputVariable::Damage);
        // 理智伤害特殊处理
        Sanity.SetCurrentValue(FMath::Max(0.0f, Sanity.GetCurrentValue() - SanityDamage));
    }
}

void UDeepCallAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UDeepCallAttributeSet, Health, OldValue);
}

void UDeepCallAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UDeepCallAttributeSet, MaxHealth, OldValue);
}

void UDeepCallAttributeSet::OnRep_Sanity(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UDeepCallAttributeSet, Sanity, OldValue);
}

void UDeepCallAttributeSet::OnRep_MaxSanity(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UDeepCallAttributeSet, MaxSanity, OldValue);
}

void UDeepCallAttributeSet::OnRep_CurrentAmmo(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UDeepCallAttributeSet, CurrentAmmo, OldValue);
}

UAbilitySystemComponent* UDeepCallAttributeSet::GetOwningAbilitySystemComponent() const
{
    return Cast<UAbilitySystemComponent>(GetOwningActor());
}

void UDeepCallAttributeSet::ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const
{
    if (Attribute.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Health"))))
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, MaxHealth.GetCurrentValue());
    }
    else if (Attribute.MatchesTag(FGameplayTag::RequestGameplayTag(FName("MaxHealth"))))
    {
        NewValue = FMath::Max(0.0f, NewValue);
    }
    else if (Attribute.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Sanity"))))
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, MaxSanity.GetCurrentValue());
    }
    else if (Attribute.MatchesTag(FGameplayTag::RequestGameplayTag(FName("MaxSanity"))))
    {
        NewValue = FMath::Max(0.0f, NewValue);
    }
    else if (Attribute.MatchesTag(FGameplayTag::RequestGameplayTag(FName("CurrentAmmo"))))
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, MaxAmmo.GetCurrentValue());
    }
    else if (Attribute.MatchesTag(FGameplayTag::RequestGameplayTag(FName("MaxAmmo"))))
    {
        NewValue = FMath::Max(0.0f, NewValue);
    }
}

bool UDeepCallAttributeSet::CheckSanityCollapse(float OldSanity, float NewSanity)
{
    // 检测理智崩溃 (穿越阈值)
    if (OldSanity > DeepCall::Constants::SanityLevel3 && NewSanity <= DeepCall::Constants::SanityLevel3)
    {
        // Level 3 崩溃 - 触发严重幻觉事件
        UE_LOG(LogTemp, Warning, TEXT("Sanity Collapse Level 3 triggered!"));
        return true;
    }
    else if (OldSanity > DeepCall::Constants::SanityLevel4 && NewSanity <= DeepCall::Constants::SanityLevel4)
    {
        // Level 4 崩溃 - 完全崩溃
        UE_LOG(LogTemp, Error, TEXT("Sanity Collapse Level 4 - TOTAL COLLAPSE!"));
        return true;
    }

    return false;
}

void UDeepCallAttributeSet::HandleDamagePostExecute(const FGameplayEffectSpec& Spec, float Damage)
{
    // 更新当前生命值
    Health.SetCurrentValue(FMath::Max(0.0f, Health.GetCurrentValue() - Damage));

    // 检查死亡
    if (Health.GetCurrentValue() <= 0.0f)
    {
        UE_LOG(LogTemp, Warning, TEXT("Player Health depleted!"));
    }
}

void UDeepCallAttributeSet::HandleHealingPostExecute(const FGameplayEffectSpec& Spec, float Healing)
{
    Health.SetCurrentValue(FMath::Min(MaxHealth.GetCurrentValue(), Health.GetCurrentValue() + Healing));
}
