# 第1章 UE5 实现方案：抵达（Arrival）

## 1. 文档目标

本文件用于把第1章设计包直接映射到 Unreal Engine 5.4 的关卡、蓝图、数据资产和脚本触发。

本章落地时，以下文档共同生效：

- `GDD_第1章_完整关卡设计.md`
- `GDD_第1章对话脚本.md`
- `GDD_第1章收集品文本.md`
- `GDD_第1章_美术设计规格.md`

若数值与旧文档冲突，以当前实现文件为准。

---

## 2. 技术基线

| 项目 | 约定 |
|------|------|
| 引擎版本 | UE 5.4+ |
| 单位换算 | 1 米 = 100 uu |
| 输入系统 | Enhanced Input |
| 角色基类 | `ADeepCallCharacter` |
| 武器基类 | `UWeaponBase` / `UWeaponDataAsset` |
| 敌人基类 | `AEnemyBase` |
| 窥视者原型 | `AWatcher` |
| 属性系统 | `UDeepCallAttributeSet` |
| 存档方式 | `SaveGame` + 章节布尔标记 |
| 音频实现 | UE Sound Cue / MetaSound / Sound Mix |

补充说明：

- `AWatcher` 当前原型文件位于 `Docs/Engineering/CppDrafts/DeepCall/Enemies/Types/Watcher.*`，接入正式工程前需要迁入主工程 `Source/DeepCall/Enemies/Types/`。
- 第1章的 `BP_C1_Wanderer_*` 可先直接基于 `AEnemyBase` 制作，等独立 `AWanderer` 类落地后再替换父类。

### 2.1 章节关键数值

| 参数 | 数值 | 来源 |
|------|------|------|
| 玩家生命 | 100 | `DeepCall::Constants::DefaultHealth` |
| 玩家理智 | 100 | `DeepCall::Constants::DefaultSanity` |
| 游荡者生命 | 50 | `DeepCall::EnemyConstants::Wanderer_Health` |
| 游荡者伤害 | 10 | `DeepCall::EnemyConstants::Wanderer_Damage` |
| 游荡者巡逻速度 | 250 cm/s | `DeepCall::EnemyConstants::Wanderer_PatrolSpeed` |
| 游荡者追击速度 | 400 cm/s | `DeepCall::EnemyConstants::Wanderer_ChaseSpeed` |
| 窥视者激活距离 | 3000 cm | `DeepCall::EnemyConstants::Watcher_ActivationRange` |
| 窥视者注视角阈值 | 30° | `DeepCall::EnemyConstants::Watcher_GazeAngleThreshold` |
| 窥视者理智消耗 | 10/秒 | `DeepCall::EnemyConstants::Watcher_SanityDrainRate` |

---

## 3. 关卡组织

## 3.1 推荐目录

```text
Content/
├── Maps/Chapter1/
│   ├── MAP_C1_Arrival_P.umap
│   ├── LI_C1_Beach.umap
│   ├── LI_C1_Huts.umap
│   ├── LI_C1_Warehouse.umap
│   ├── LI_C1_Tunnels.umap
│   ├── LI_C1_Lighthouse.umap
│   └── LI_C1_Safehouse.umap
├── Blueprints/Chapter1/
│   ├── Flow/
│   ├── Collectibles/
│   ├── Triggers/
│   ├── Narrative/
│   └── Interactables/
└── Data/Chapter1/
    ├── DT_C1_Collectibles
    ├── DT_C1_EncounterTuning
    └── DA_C1_ChapterConfig
```

## 3.2 Persistent Level 职责

`MAP_C1_Arrival_P.umap` 负责：

- Player Start
- GameMode / HUD / Checkpoint 初始化
- 章节状态机 `BP_C1_ChapterFlow`
- Level Instance 的加载与卸载
- 章节结算和跳转到第2章入口

## 3.3 分区职责

| 子关卡 | 职责 | 备注 |
|------|------|------|
| `LI_C1_Beach` | 开场、船难、萨拉的第一封信、潮汐池异象 | 无敌人压力 |
| `LI_C1_Huts` | 探索教学、首个游荡者、霰弹枪获取 | 引入探索和潜行 |
| `LI_C1_Warehouse` | 首场强制战斗、货物清单 | 引入掩体交火 |
| `LI_C1_Tunnels` | 窥视者、理智强压、研究员录音 | 引入“不要看” |
| `LI_C1_Lighthouse` | 照片、崩溃事件、第二封信 | 本章高潮 |
| `LI_C1_Safehouse` | 存档、无线电、远眺城镇 | 收尾与钩子 |

---

## 4. 蓝图与资产清单

## 4.1 核心流程蓝图

| 资产名 | 类型 | 父类 | 职责 |
|------|------|------|------|
| `BP_C1_ChapterFlow` | Blueprint Actor | `AActor` | 管理章节状态、完成条件、结算 |
| `BP_C1_Checkpoint` | Blueprint Actor | `AActor` | 自动/手动存档点 |
| `BP_C1_ChapterExit` | Blueprint Actor | `AActor` | 章节结束、统计写入、跳转 |

## 4.2 叙事与交互蓝图

| 资产名 | 类型 | 父类 | 职责 |
|------|------|------|------|
| `BP_C1_SarahLetter_Beach` | Interactable | `AActor` | 海滩第一封信 |
| `BP_C1_TidePoolVision` | Trigger | `AActor` | 潮汐池异象与理智 -5 |
| `BP_C1_FisherDiary` | Interactable | `AActor` | 渔民日记 |
| `BP_C1_CargoManifest` | Interactable | `AActor` | 货物清单 |
| `BP_C1_ResearcherTranscript` | Interactable | `AActor` | 研究员录音转录 |
| `BP_C1_LighthousePhoto` | Interactable | `AActor` | 灯塔照片 |
| `BP_C1_SarahLetter_Lighthouse` | Interactable | `AActor` | 灯塔信件 |
| `BP_C1_SafehouseRadio` | Interactable | `AActor` | 三段式收音机事件 |

## 4.3 战斗与事件蓝图

| 资产名 | 类型 | 父类 | 职责 |
|------|------|------|------|
| `BP_C1_Wanderer_Hut` | Character BP | `AEnemyBase` | 小屋区域游荡者 |
| `BP_C1_Wanderer_Warehouse_A` | Character BP | `AEnemyBase` | 仓库敌人1 |
| `BP_C1_Wanderer_Warehouse_B` | Character BP | `AEnemyBase` | 仓库敌人2 |
| `BP_C1_Watcher_Tunnel` | Character BP | `AWatcher` | 地下通道窥视者 |
| `BP_C1_WarehouseCombatController` | Blueprint Actor | `AActor` | 仓库分阶段激活敌人 |
| `BP_C1_LighthouseBreakSequence` | Blueprint Actor | `AActor` | 灯塔崩溃、幻觉和恢复 |

## 4.4 数据资产

| 资产名 | 类型 | 用途 |
|------|------|------|
| `DT_C1_Collectibles` | Data Table | 7个收集品的 ID、文案、区域、理智影响 |
| `DT_C1_EncounterTuning` | Data Table | 仓库战斗、窥视者和崩溃事件调参 |
| `DA_C1_ChapterConfig` | Data Asset | 时长、资源预算、统计字段和章节完成条件 |

---

## 5. 章节状态机

```text
Beach
  -> Huts
  -> Warehouse
  -> Tunnels
  -> Lighthouse
  -> Safehouse
  -> ChapterComplete
```

## 5.1 推荐状态字段

| 字段名 | 类型 | 含义 |
|------|------|------|
| `CurrentChapterStage` | Enum | 当前章节阶段 |
| `bBeachLetterCollected` | Bool | 是否拿到第一封信 |
| `bTidePoolVisionTriggered` | Bool | 是否看过潮汐池异象 |
| `bWarehouseCombatCleared` | Bool | 仓库战斗是否完成 |
| `bWatcherPassed` | Bool | 是否通过窥视者区域 |
| `bLighthouseBreakFinished` | Bool | 灯塔崩溃是否完成 |
| `bSafehouseRadioSolved` | Bool | 收音机是否听到第三段 |
| `Chapter1CollectiblesFound` | Int | 当前收集数 |
| `Chapter1KillCount` | Int | 当前击杀数 |
| `Chapter1SanityBreaks` | Int | 当前崩溃次数 |

---

## 6. 关键脚本触发

## 6.1 海滩

| 触发ID | 触发方式 | 结果 |
|------|------|------|
| `C1_Beach_Intro` | BeginPlay | 镜头淡入、环境音开启 |
| `C1_Beach_Letter` | 拾取信件 | 开启主线目标“继续前进” |
| `C1_Beach_TidePool` | Trigger Volume | 黑影、水下低频、理智 -5 |
| `C1_Beach_Exit` | 进入木栈道出口 | 切换到 Huts 阶段 |

## 6.2 小屋群

| 触发ID | 触发方式 | 结果 |
|------|------|------|
| `C1_Huts_Enter` | 进入区域 | 环境 Narration |
| `C1_Huts_Diary` | 互动渔民日记 | 收集品 +1 |
| `C1_Huts_WandererSeen` | 玩家进入敌人视野/背后区域 | 首次遭遇游荡者 |
| `C1_Huts_ShotgunPickup` | 拾取武器 | 装备霰弹枪或加入库存 |

## 6.3 仓库

| 触发ID | 触发方式 | 结果 |
|------|------|------|
| `C1_Warehouse_Practice` | 进入练习区 | 开启木箱练枪反馈 |
| `C1_Warehouse_CombatStart` | 进入主战斗区 | 激活敌人1，10秒后可激活敌人2 |
| `C1_Warehouse_KeyDrop` | 敌人2死亡 | 掉落钥匙 |
| `C1_Warehouse_Manifest` | 互动文件 | 收集品 +1 |
| `C1_Warehouse_Exit` | 开门成功 | 切换到 Tunnels 阶段 |

## 6.4 地下通道

| 触发ID | 触发方式 | 结果 |
|------|------|------|
| `C1_Tunnel_Enter` | 进入区域 | 手电筒/环境压迫提示 |
| `C1_Tunnel_WatcherTeach` | 首次看向窥视者 | 显示“不要看” |
| `C1_Tunnel_Transcript` | 进入资源房互动 | 收集品 +1 |
| `C1_Tunnel_SafePoint` | 通过窥视者后 | 自动存档 |

## 6.5 灯塔

| 触发ID | 触发方式 | 结果 |
|------|------|------|
| `C1_Lighthouse_Photo` | 拾取照片 | 收集品 +1，理智 -5 |
| `C1_Lighthouse_BreakStart` | 互动控制台 | 启动崩溃序列 |
| `C1_Lighthouse_BreakEnd` | 崩溃结束 | 恢复理智到 30，统计崩溃 +1 |
| `C1_Lighthouse_Letter` | 互动信件 | 收集品 +1，目标更新到镇中心/马洛斯 |

## 6.6 安全屋

| 触发ID | 触发方式 | 结果 |
|------|------|------|
| `C1_Safehouse_Enter` | 进入安全屋 | 解锁存档与补给 |
| `C1_Safehouse_Radio_1` | 第1次互动 | 杂音 |
| `C1_Safehouse_Radio_2` | 第2次互动 | 隐约人声 |
| `C1_Safehouse_Radio_3` | 第3次互动 | 完整警告，收集品 +1 |
| `C1_Safehouse_End` | 玩家确认离开 | 写入结算并结束章节 |

---

## 7. 收集品数据约定

## 7.1 追踪 ID

| ID | 名称 | 区域 | 必要性 |
|------|------|------|------|
| `C1_COL_01` | 萨拉的信（部分） | 海滩 | 必拿 |
| `C1_COL_02` | 渔民日记片段 | 小屋群 | 可选 |
| `C1_COL_03` | 货物清单 | 仓库 | 可选 |
| `C1_COL_04` | 研究员的录音转录 | 地下通道 | 可选 |
| `C1_COL_05` | 灯塔照片 | 灯塔 | 必拿 |
| `C1_COL_06` | 灯塔信件 | 灯塔 | 必拿 |
| `C1_COL_07` | 无线电警告 | 安全屋 | 必拿 |

## 7.2 Data Table 字段

| 字段 | 类型 | 说明 |
|------|------|------|
| `CollectibleId` | Name | 唯一ID |
| `DisplayName` | Text | UI显示名称 |
| `Area` | Name | 所属区域 |
| `DescriptionText` | Text | 正文 |
| `SanityDelta` | Float | 阅读时理智变化 |
| `bRequiredForChapterStats` | Bool | 是否计入章节统计 |
| `bRequiredForTrueEnding` | Bool | 是否为真结局前置 |

---

## 8. 事件实现建议

## 8.1 仓库战斗控制器

`BP_C1_WarehouseCombatController` 推荐包含：

- `EnemyARef`
- `EnemyBRef`
- `bEnemyBUnlocked`
- `CombatStartTime`
- `OnEnemyADeath`
- `OnEnemyBDeath`

逻辑规则：

1. 玩家进入仓库主区后，仅激活敌人1。
2. 玩家对敌人1造成伤害，或进入 10 秒后，激活敌人2。
3. 敌人1死亡后，敌人2移动速度提高 20%。
4. 两个敌人死亡后，解锁出口门并可读取货物清单。

## 8.2 窥视者实现建议

`BP_C1_Watcher_Tunnel` 规则：

- 进入 3000 cm 范围激活。
- 与玩家视线夹角小于等于 30° 时进入 Watching。
- Watching 状态每秒理智 -10。
- 玩家背对或脱离视线后，延迟 0.5 秒回到 Active。
- 禁止被普通武器击杀。

## 8.3 灯塔崩溃事件

`BP_C1_LighthouseBreakSequence` 事件流：

1. 锁定区域出口。
2. 播放控制台电流声和无线电低语。
3. 0.3 秒后开始灯光闪烁。
4. 强制把理智拉到 0，并写入一次崩溃统计。
5. 开启 Post Process、幻影敌人和准星漂移。
6. 1.5 分钟内逐步恢复到理智 30。
7. 在控制台处生成第二封信件。
8. 解锁出口，推进到 Safehouse。

---

## 9. 音频与 UI 接口

| 系统 | 接口 | 用途 |
|------|------|------|
| HUD | `UpdateSanity(float)` | 实时显示理智变化 |
| HUD | `ShowWatcherWarning()` | 首次显示“不要看” |
| Audio | `SetChapterTensionState(Name)` | 切换 Explore / Suspense / Combat / Breakdown / Relief |
| Audio | `SetSanityMix(float)` | 根据理智值推送混音参数 |
| Narrative | `PlayNarrationRow(Name)` | 触发旁白与收集品展示 |

---

## 10. 制作顺序

1. 先搭 `MAP_C1_Arrival_P` 和 6 个子关卡白盒。
2. 接上 `BP_C1_ChapterFlow`，打通海滩到安全屋的空流程。
3. 完成海滩、小屋群和仓库的交互与战斗。
4. 接入窥视者和地下通道理智压力。
5. 实现灯塔崩溃和安全屋收尾。
6. 最后补收集品 UI、章节结算和音频状态。

---

## 11. DoD（完成定义）

- 第1章可以从头到尾连续通关。
- 7 个收集品均能读取并正确计数。
- 仓库战斗、窥视者教学和灯塔崩溃三段核心体验完整。
- 安全屋的无线电可以三段递进触发。
- 章节结算字段与对话脚本变量一致。
- 在 GTX 1060 目标下，单区域战斗帧率目标保持 60 FPS。

---

*文档版本：1.0*  
*创建日期：2026-04-18*  
*关联文档：GDD_第1章_完整关卡设计.md、GDD_第1章对话脚本.md、GDD_第1章收集品文本.md、../../Engineering/Unreal/README.md、../../Engineering/Blueprints/BP_Implementation_Guide.md*
