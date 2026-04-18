# DEEP CALL — 虚幻引擎5 项目架构文档

**版本**: 0.1
**日期**: 2026-04-18
**团队规模**: 2人小团队（Blueprint优先策略）
**引擎版本**: UE 5.4+

---

## 一、项目初始化指南

### 1.1 创建新项目

```bash
# 使用虚幻引擎创建空白C++项目
# 或在Epic Games Launcher中：
# 新项目 → C++ → 空白 → 项目名称：DeepCall
```

**项目设置**:
- 模板：空白（Blank）
- 类别：游戏（Games）
- 平台：PC（Windows/Mac）
- 质量：最高（Maximum）
- 虚幻版本：5.4+

### 1.2 必需插件

| 插件 | 用途 | 必需 |
|------|------|------|
| GameplayAbilities | GAS能力系统 | ✅ |
| GameplayTasks | GAS任务系统 | ✅ |
| GameplayTags | 游戏标签系统 | ✅ |
| EnhancedInput | 增强输入系统 | ✅ |
| MotionMatching | 动画匹配（可选） | ❌ |

### 1.3.Build.cs 配置

在 `DeepCall.Build.cs` 中添加：

```csharp
PublicDependencyModuleNames.AddRange(
    new string[]
    {
        // ... existing modules ...
        "GameplayAbilities",
        "GameplayTasks",
        "GameplayTags",
        "EnhancedInput"
    }
);
```

---

## 二、目录结构

```
DeepCall/
├── Content/
│   ├── Blueprints/
│   │   ├── Characters/           # 角色蓝图
│   │   │   ├── BP_PlayerCharacter.uasset
│   │   │   └── Animations/
│   │   ├── Weapons/              # 武器蓝图
│   │   │   ├── BP_Revolver.uasset
│   │   │   ├── BP_Shotgun.uasset
│   │   │   └── Components/
│   │   │       └── WeaponComponent.uasset
│   │   ├── Enemies/              # 敌人蓝图
│   │   │   ├── BP_Wanderer.uasset
│   │   │   ├── BP_Watcher.uasset
│   │   │   └── AI/
│   │   ├── UI/                   # UI元素
│   │   ├── Effects/             # 视觉效果
│   │   └── LevelPrototypes/     # 白盒关卡
│   │
│   ├── Maps/
│   │   ├── Chapter1/             # 第1章关卡
│   │   └── TestLevels/           # 测试关卡
│   │
│   ├── Audio/
│   │   ├── SFX/
│   │   └── Music/
│   │
│   └── DataRegistry/             # 数据表
│       ├── DT_WeaponStats.uasset
│       ├── DT_EnemyStats.uasset
│       └── DT_SanityEffects.uasset
│
├── Source/
│   └── DeepCall/
│       ├── DeepCall.h            # 主头文件
│       ├── DeepCall.cpp
│       │
│       ├── Core/                  # 核心系统
│       │   ├── DeepCallGameMode.h
│       │   ├── DeepCallPlayerController.h
│       │   └── DeepCallSaveGame.h
│       │
│       ├── Character/             # 角色系统
│       │   ├── DeepCallCharacter.h
│       │   ├── Components/
│       │   │   ├── UCameraComponent.h
│       │   │   ├── UHealthComponent.h
│       │   │   ├── USanityComponent.h
│       │   │   ├── UInventoryComponent.h
│       │   │   └── UWeaponComponent.h
│       │   └── Input/
│       │       └── DeepCallInputConfig.h
│       │
│       ├── GAS/                  # Gameplay Ability System
│       │   ├── Abilities/
│       │   │   ├── DeepCallGameplayAbility.h
│       │   │   ├── GA_FireWeapon.h
│       │   │   ├── GA_Reload.h
│       │   │   ├── GA_Sprint.h
│       │   │   └── GA_SanityDrain.h
│       │   ├── Effects/
│       │   │   ├── GE_Damage.h
│       │   │   ├── GE_Healing.h
│       │   │   └── GE_SanityEffect.h
│       │   ├── Attributes/
│       │   │   ├── DeepCallAttributeSet.h
│       │   │   └── SetByCallerMagnitudes.h
│       │   └── Tags/
│       │       └── GameplayTagLibrary.h
│       │
│       ├── Weapons/               # 武器系统
│       │   ├── Base/
│       │   │   ├── WeaponBase.h
│       │   │   ├── ProjectileWeaponBase.h
│       │   │   └── HitEffectActor.h
│       │   ├── Types/
│       │   │   ├── Revolver.h
│       │   │   └── Shotgun.h
│       │   └── Data/
│       │       └── WeaponDataAsset.h
│       │
│       ├── Enemies/               # 敌人系统
│       │   ├── Base/
│       │   │   ├── EnemyBase.h
│       │   │   ├── EnemyController.h
│       │   │   └── EnemyStateMachine.h
│       │   ├── AI/
│       │   │   ├── EQS_EnemyQueries.h
│       │   │   └── BT_EnemyBehavior.uasset
│       │   └── Types/
│       │       ├── Wanderer.h
│       │       └── Watcher.h
│       │
│       ├── Systems/               # 游戏系统
│       │   ├── SanitySystem/
│       │   │   ├── SanitySubsystem.h
│       │   │   └── SanityEffectTypes.h
│       │   ├── NarrativeSystem/
│       │   │   ├── NarrativeSubsystem.h
│       │   │   └── CollectibleData.h
│       │   └── SaveSystem/
│       │       ├── SaveSubsystem.h
│       │       └── SaveTypes.h
│       │
│       └── Utils/
│           ├── DeepCallFunctionLibrary.h
│           └── MathUtils.h
│
├── Config/
│   ├── DefaultEngine.ini         # 引擎配置
│   ├── DefaultGame.ini           # 游戏配置
│   └── DefaultInput.ini          # 输入配置
│
└── DeepCall.uproject
```

---

## 三、C++ / Blueprint 分工策略

### 3.1 核心原则

| 层级 | 实现方式 | 理由 |
|------|---------|------|
| **引擎扩展** | C++ | 自定义Character Movement、碰撞通道 |
| **Gameplay逻辑** | C++ (暴露给BP) | GAS、属性复制必须C++ |
| **具体行为** | Blueprint | 设计师友好、快速迭代 |
| **数据资产** | DataAsset/Table | 可热更新、策划友好 |
| **UI逻辑** | Blueprint | Widget蓝图更直观 |
| **动画** | Blueprint | AnimGraph可视化 |

### 3.2 C++ 必做清单（不可Blueprint替代）

- [x] `UPROPERTY` 管理的GC所有 `UObject*`
- [x] `Tick` 中的每帧逻辑
- [x] GAS能力与属性集
- [x] 网络复制逻辑
- [x] 自定义碰撞通道
- [x] `TSharedPtr` / `TWeakPtr` 非UObject指针

### 3.3 Blueprint 友好区域

- [ ] 武器具体参数调整
- [ ] 敌人行为树节点扩展
- [ ] UI界面设计
- [ ] 关卡蓝图中场景流程
- [ ] 动画状态机

---

## 四、核心技术规格

### 4.1 输入系统 (Enhanced Input)

```
映射上下文：
├── IMC_Default
│   ├── 移动 (WASD) → Move
│   ├── 视角 (Mouse) → Look
│   ├── 跳跃 (Space) → Jump
│   ├── 冲刺 (LeftShift) → Sprint
│   ├── 蹲伏 (LeftCtrl) → Crouch
│   ├── 开火 (LeftMouse) → Fire
│   ├── 装填 (R) → Reload
│   ├── 切换武器 (1/2) → SwitchWeapon
│   └── 互动 (E) → Interact
```

### 4.2 GAS 标签体系

```
GameplayTags 层次结构：
Root
├── DeepCall
│   ├── Ability
│   │   ├── Fire
│   │   │   ├── Revolver
│   │   │   └── Shotgun
│   │   ├── Reload
│   │   ├── Sprint
│   │   └── SanityDrain
│   ├── State
│   │   ├── Stunned
│   │   ├── Freezed
│   │   └── Dead
│   ├── Damage
│   │   ├── Physical
│   │   └── Sanity
│   ├── Weapon
│   │   ├── Revolver
│   │   └── Shotgun
│   └── Event
│       ├── OnHit
│       ├── OnKill
│       └── OnSanityBreak
```

### 4.3 属性复制策略

```cpp
// DeepCallAttributeSet.h
UCLASS()
class UDeepCallAttributeSet : public UAttributeSet
{
    GENERATED_BODY()

public:
    // 生命值
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health)
    FGameplayAttributeData Health;
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, Health)

    // 理智值
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Sanity)
    FGameplayAttributeData Sanity;
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, Sanity)

    // 弹药
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Ammo)
    FGameplayAttributeData Ammo;
    ATTRIBUTE_ACCESSORS(UDeepCallAttributeSet, Ammo)
};
```

---

## 五、Nanite / Lumen 配置

### 5.1 Nanite 启用

```
适合 Nanite 的资产：
✅ 静态岩石/地形
✅ 模块化建筑套件
✅ 密集植被
✅ 高面数环境道具

不适合 Nanite：
❌ 骨骼网格（角色、敌人）
❌ 样条网格
❌ 程序化网格
❌ 复杂裁剪遮罩
```

### 5.2 性能目标

| 指标 | 目标 | 最低 |
|------|------|------|
| 帧率 | 60 FPS | 30 FPS |
| Draw Calls | < 400 | < 600 |
| Nanite实例 | < 100万/场景 | < 200万 |
| GPU负载 | < 6ms | < 10ms |

---

## 六、开发工作流

### 6.1 迭代顺序

```
第1周：基础框架
├── 创建项目结构
├── 实现角色移动
├── 搭建GAS框架
└── 武器射击原型

第2周：核心Gameplay
├── 左轮手枪完整实现
├── 游荡者AI
├── 理智系统基础
└── 第一个白盒关卡

第3周：敌人与叙事
├── 窥视者实现
├── 收集品系统
├── 对话触发器
└── 存档基础

第4周：打磨
├── 视觉特效
├── 平衡调整
└── 性能优化
```

### 6.2 命名规范

```
C++ 类：
├── AActor 派生: ADeepCall_Wanderer
├── UActorComponent: USanityComponent
├── UGameplayAbility: UGA_FireWeapon
├── UAttributeSet: UDeepCallAttributeSet
└── UDataAsset: UWeaponDataAsset

Blueprint:
├── BP_Actor: BP_Wanderer
├── BP_Component: BP_WeaponComponent
├── BP_Widget: WBP_HealthBar
├── BP_DataAsset: DTA_Revolver
└── BP_Enum: EEnemyState

变量命名：
├── m_bIsAttacking (bool, member)
├── m_Health (float, member)
├── TargetLocation (FVector, parameter)
├── MaxHealth (float, config)
└── OnDamageTaken (FDelegate, event)
```

---

*文档版本：0.1*
*创建日期：2026-04-18*
*虚幻工程师：UnrealSystemsEngineer*
