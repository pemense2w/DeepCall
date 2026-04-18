// Deep Call — 虚幻引擎5 项目
// 核心命名空间与常量定义

#pragma once

#include "CoreMinimal.h"

namespace DeepCall
{
    // ========================
    // 游戏标签定义
    // ========================
    namespace Tags
    {
        // 能力标签
        const FName Ability_Fire = TEXT("Ability.Fire");
        const FName Ability_Reload = TEXT("Ability.Reload");
        const FName Ability_Sprint = TEXT("Ability.Sprint");
        const FName Ability_SanityDrain = TEXT("Ability.SanityDrain");

        // 武器类型
        const FName Weapon_Revolver = TEXT("Weapon.Revolver");
        const FName Weapon_Shotgun = TEXT("Weapon.Shotgun");

        // 状态标签
        const FName State_Dead = TEXT("State.Dead");
        const FName State_Stunned = TEXT("State.Stunned");
        const FName State_Recovering = TEXT("State.Recovering");

        // 伤害类型
        const FName Damage_Physical = TEXT("Damage.Physical");
        const FName Damage_Sanity = TEXT("Damage.Sanity");

        // 事件标签
        const FName Event_OnHit = TEXT("Event.OnHit");
        const FName Event_OnKill = TEXT("Event.OnKill");
        const FName Event_OnSanityBreak = TEXT("Event.OnSanityBreak");
    }

    // ========================
    // 数值常量
    // ========================
    namespace Constants
    {
        // 角色属性
        constexpr float DefaultHealth = 100.0f;
        constexpr float DefaultMaxHealth = 100.0f;
        constexpr float DefaultSanity = 100.0f;
        constexpr float DefaultMaxSanity = 100.0f;

        // 移动速度 (cm/s)
        constexpr float WalkSpeed = 300.0f;
        constexpr float RunSpeed = 600.0f;
        constexpr float CrouchSpeed = 150.0f;
        constexpr float SprintSpeed = 800.0f;

        // 武器参数
        constexpr int32 RevolverMagazineSize = 6;
        constexpr int32 ShotgunMagazineSize = 6;

        // 理智阈值
        constexpr float SanityLevel0 = 100.0f;  // 正常
        constexpr float SanityLevel1 = 70.0f;   // 轻微异常
        constexpr float SanityLevel2 = 40.0f;   // 中度扭曲
        constexpr float SanityLevel3 = 20.0f;   // 严重幻觉
        constexpr float SanityLevel4 = 0.0f;   // 崩溃
    }

    // ========================
    // 敌人AI参数
    // ========================
    namespace EnemyConstants
    {
        // 游荡者
        constexpr float Wanderer_Health = 50.0f;
        constexpr float Wanderer_SightDistance = 1500.0f;  // cm
        constexpr float Wanderer_SightAngle = 120.0f;      // degrees
        constexpr float Wanderer_Damage = 10.0f;
        constexpr float Wanderer_ChaseSpeed = 400.0f;
        constexpr float Wanderer_PatrolSpeed = 250.0f;

        // 窥视者
        constexpr float Watcher_ActivationRange = 3000.0f; // cm
        constexpr float Watcher_SanityDrainRate = 10.0f;   // per second
        constexpr float Watcher_GazeAngleThreshold = 30.0f; // degrees
    }

    // ========================
    // 调试开关
    // ========================
    namespace Debug
    {
        // 在Shipping中自动关闭
        #if WITH_EDITOR
            constexpr bool bDrawDebugAI = true;
            constexpr bool bDrawDebugSanity = true;
            constexpr bool bDrawDebugWeapon = true;
        #else
            constexpr bool bDrawDebugAI = false;
            constexpr bool bDrawDebugSanity = false;
            constexpr bool bDrawDebugWeapon = false;
        #endif
    }
}
