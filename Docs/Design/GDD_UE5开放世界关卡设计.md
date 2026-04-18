# UE5开放世界与关卡设计文档 — DEEP CALL

**项目**：克苏鲁叙事FPS
**引擎**：Unreal Engine 5.4
**版本**：0.1
**创建日期**：2026-04-18
**关联文档**：GDD_叙事大纲.md、GDD_传说架构.md、GDD_技术美术优化方案.md、GDD_第1章_完整关卡设计.md

---

## 一、世界整体架构

### 1.1 世界规模决策

| 决策项 | 选择 | 理由 |
|--------|------|------|
| 总面积 | 4km² (2km×2km) | 叙事需求 × 性能平衡 |
| 地形类型 | 沿海丘陵 + 海底遗迹 | 契合克苏鲁深渊主题 |
| 章节划分 | 6个独立章节Level | 适配World Partition流式 |

### 1.2 世界分区图

```
┌─────────────────────────────────────────────────────────────────┐
│                         DEEP CALL 世界                          │
│                      总面积：4km² (2km×2km)                     │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│   ┌─────────────────────────────────────────────────────────┐   │
│   │              深渊湾沿海区 (1.5km²)                       │   │
│   │  ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐        │   │
│   │  │ A1  │ │ A2  │ │ A3  │ │ A4  │ │ A5  │ │ A6  │        │   │
│   │  │海滩 │ │小屋 │ │悬崖 │ │码头 │ │灯塔 │ │地下 │        │   │
│   │  └─────┘ └─────┘ └─────┘ └─────┘ └─────┘ └─────┘        │   │
│   │     第1章主要区域                                        │   │
│   └─────────────────────────────────────────────────────────┘   │
│                                                                 │
│   ┌─────────────────────────────────────────────────────────┐   │
│   │              小镇中心区 (1km²)                          │   │
│   │  ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐                        │   │
│   │  │ B1  │ │ B2  │ │ B3  │ │ B4  │                        │   │
│   │  │街道 │ │教堂 │ │马洛斯│ │市政 │                        │   │
│   │  └─────┘ └─────┘ └─────┘ └─────┘                        │   │
│   │     第2章主要区域                                        │   │
│   └─────────────────────────────────────────────────────────┘   │
│                                                                 │
│   ┌─────────────────────────────────────────────────────────┐   │
│   │              研究设施区 (0.5km²)                         │   │
│   │  ┌─────┐ ┌─────┐ ┌─────┐                               │   │
│   │  │ C1  │ │ C2  │ │ C3  │                               │   │
│   │  │地上 │ │地下 │ │核心 │                               │   │
│   │  │入口 │ │研究 │ │实验 │                               │   │
│   │  └─────┘ └─────┘ └─────┘                               │   │
│   │     第3-4章主要区域                                     │   │
│   └─────────────────────────────────────────────────────────┘   │
│                                                                 │
│   ┌─────────────────────────────────────────────────────────┐   │
│   │              深渊入口 (剧情解锁)                         │   │
│   │  ┌─────┐ ┌─────┐ ┌─────┐                               │   │
│   │  │ D1  │ │ D2  │ │ D3  │                               │   │
│   │  │海底 │ │遗迹 │ │核心 │                               │   │
│   │  │通道 │ │大厅 │ │祭坛 │                               │   │
│   │  └─────┘ └─────┘ └─────┘                               │   │
│   │     第5-6章区域                                         │   │
│   └─────────────────────────────────────────────────────────┘   │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

### 1.3 World Partition 网格配置

```
Cell Size: 128m (中等密度，平衡流式精度与性能开销)

┌──────────┬──────────┬──────────┬──────────┐
│  A1海滩  │  A2小屋  │  B1街道  │  B2教堂  │
├──────────┼──────────┼──────────┼──────────┤
│  A3悬崖  │  A4码头  │  B3马洛斯 │  B4市政  │
├──────────┼──────────┼──────────┼──────────┤
│  A5灯塔  │  A6地下  │  C1地上  │  C2地下  │
├──────────┼──────────┼──────────┼──────────┤
│  D1海底  │  D2遗迹  │  D3祭坛  │  预留    │
└──────────┴──────────┴──────────┴──────────┘
```

---

## 二、章节级关卡架构

### 2.1 目录结构

```
Content/
└── Levels/
    ├── World_Persistent.umap              (永远加载：全局系统Actor)
    │
    ├── Chapter_01_Arrival/
    │   ├── Ch01_Persistent.umap          (本章核心GameMode)
    │   ├── Ch01_Beach.umap                (Zone_A1)
    │   ├── Ch01_Cabins.umap               (Zone_A2)
    │   ├── Ch01_Dock.umap                 (Zone_A4)
    │   ├── Ch01_Underground.umap          (Zone_A6)
    │   ├── Ch01_Lighthouse.umap            (Zone_A5)
    │   └── Ch01_SafeHouse.umap             (Zone_A1 固定加载)
    │
    ├── Chapter_02_Descent/
    ├── Chapter_03_Revelation/
    ├── Chapter_04_Choice/
    ├── Chapter_05_Deep/
    └── Chapter_06_Apotheosis/
```

### 2.2 加载配置

| 加载类型 | 范围 | 内容 | 示例 |
|---------|------|------|------|
| Always Loaded | 玩家周围0-200m | Nanite完整几何、Lumen光照 | 当前区域核心 |
| Streaming | 200-500m | HLOD Level 1、LOD1 | 相邻区域 |
| Low Priority | 500-1000m | HLOD Level 2、LOD2 | 远处建筑 |
| Distance Field | 1000m+ | 地形 + 大气 | 世界边缘 |

### 2.3 Always Loaded 区域设计

**核心原则**：永远加载区域只放置：
- 关键剧情触发器
- 全局系统Actor（GameMode、PlayerStart）
- 无法流式卸载的核心结构

**第1章 Always Loaded 清单：**
```
Ch01_Persistent.umap 永远加载Actor：
├─ BP_FPSPlayerController
├─ BP_SanitySystem
├─ BP_EnemySpawnManager
├─ BP_InventorySystem
├─ BP_Chapter01_GameMode
├─ SP_PlayerStart (灯塔底部起始点)
└─ TriggerBox_ChapterEnd (安全屋出口)
```

---

## 三、第1章详细关卡设计

### 3.1 海滩区域 (Ch01_Beach)

**关卡规格：**
| 属性 | 值 |
|------|-----|
| 网格单元 | Zone_A1 (128m × 128m) |
| 实际尺寸 | 80m × 40m |
| 流式优先级 | High |
| 关卡类型 | 开放地形 |

**地形布局：**
```
                    [海洋边缘]  ← 物理边界
                         ↑
    ┌──────────────────────────────────────────────────────┐
    │                                                      │
    │   [岩石群]                [潮汐池]       [木栈道]   │
    │   (阻挡/环境叙事)         ★异象触发      ↓          │
    │        │                      │                    │
    │    [尸体残骸]            [船难残骸]                  │
    │    (环境叙事)            ★玩家起点                   │
    │        │                      │                    │
    │        └──────────────────────┴───────────────     │
    │                              │                      │
    │                         [区域出口]                  │
    └──────────────────────────────────────────────────────┘
```

**Nanite资产清单：**
| 资产类型 | 示例Asset | Triangle预算 | 使用Nanite |
|---------|----------|-------------|------------|
| 大型岩石 | SM_Rock_Cliff_01 | 5,000 | ✅ |
| 船只残骸 | SM_Boat_Wreck_01 | 8,000 | ✅ |
| 木栈道 | SM_Dock_Wooden_01 | 3,000 | ✅ |
| 散落道具 | SM_Dufflebag_01 | 500 | ✅ |
| 小型岩石 | SM_Rock_Small_## | 200 | ✅ |

**程序化植被 PCG Graph：**
```
PCG Graph: Beach_Vegetation

Surface: Ch01_Beach_Landscape

Scatter Layers:
├─ Layer 1: 浮木 (10-15个)
│   └─ Density: 0.1, Random Rotation: On, Random Scale: 0.8-1.2
│
├─ Layer 2: 海草 (30-40个)
│   └─ Density: 0.3, Align To Normal: On, Cluster: On
│
└─ Layer 3: 鹅卵石 (200+个)
    └─ Density: 2.0, Scale: 0.1-0.3, Random Rotation: On

Filters:
├─ Slope: < 15°
├─ Distance From Path: > 1m
└─ Distance From Pool Center: > 3m
```

**脚本事件：潮汐池异象**
| 参数 | 值 |
|------|-----|
| 触发位置 | 潮汐池中心点 |
| 触发方式 | 玩家进入半径5m范围 |
| 视觉效果 | 水下闪过巨大黑影 + 涟漪扩散 |
| 音频效果 | 低频脉冲音 (30Hz) + 水花 |
| 理智影响 | -5 |
| 持续时间 | 3秒 |

### 3.2 废弃小屋群 (Ch01_Cabins)

**关卡规格：**
| 属性 | 值 |
|------|-----|
| 网格单元 | Zone_A2 (128m × 128m) |
| 实际尺寸 | 60m × 60m |
| 流式优先级 | High |
| 关卡类型 | 开放 + 建筑内部 |

**区域布局：**
```
                    [悬崖边缘]
                         ↑
    ┌────────────────────────────────────────────────────┐
    │                                                    │
    │   [小屋1]          [井]            [小屋3]        │
    │   资源点         ★捷径入口          剧情点         │
    │      │              │                │            │
    │      └──────────────┴────────────────┘            │
    │                     │                              │
    │                [中央空地]                          │
    │                 (汇合点)                           │
    │                     │                              │
    │   [小屋2]───────────┴───────────[敌人巡逻区]      │
    │   潜行教学                              ↑          │
    │       │                            [游荡者]       │
    │       ↓                                  │        │
    │   [隐藏弹药]                             │        │
    │                                          ↓        │
    │                                    [码头仓库]      │
    └────────────────────────────────────────────────────┘
```

**建筑资产库：**
| 建筑类型 | 变体数 | Nanite | HLOD | 内部可进入 |
|---------|-------|--------|------|-----------|
| SM_Cabin_Small | 3 | ✅ | ✅ | ✅ |
| SM_Cabin_Large | 1 | ✅ | ✅ | ✅ |
| SM_Warehouse | 2 | ✅ | ✅ | ✅ |
| SM_Well | 1 | ✅ | ✅ | ❌ |
| SM_Fence | 2 | ✅ | 合并 | ❌ |

**敌人配置：**
| 敌人 | 数量 | 行为 | AI控制器 |
|------|------|------|---------|
| BP_Wanderer | 1 | 固定巡逻路线 | BT_Patrol |

**巡逻路线 (Wanderer_01)：**
```
Waypoint_0: 小屋2门口 (停留3秒)
    ↓
Waypoint_1: 中央空地边缘 (停留5秒)
    ↓
Waypoint_2: 小屋3侧面 (停留3秒)
    ↓
[循环]
```

**PCG填充配置：**
```
PCG Graph: Cabins_Environment

Zone_A (小屋周边，高密度):
├─ 木桶: 5-8个
├─ 渔网碎片: 8-12个
└─ 破损家具: 3-5个

Zone_B (空地区域，中密度):
├─ 杂草: 50+个
├─ 小石块: 20+个
└─ 落叶: 100+个

Zone_C (边缘区域，低密度):
├─ 藤蔓: 2-3个
└─ 倒塌栅栏: 1-2个

排除规则:
├─ 排除建筑内部 (Collision查询)
├─ 排除路径宽度 < 2m的区域
└─ 排除井口周围 3m范围
```

### 3.3 码头仓库 (Ch01_Dock)

**关卡规格：**
| 属性 | 值 |
|------|-----|
| 网格单元 | Zone_A4 (独立室内关卡) |
| 实际尺寸 | 30m × 20m × 8m |
| 关卡类型 | 室内 (非流式) |
| 敌人数量 | 2 |

**战斗空间设计：**
```
    [入口大门] ← 关闭，玩家进入后激活
         │
         ↓
    ┌─────────────────────────────────────────┐
    │                                         │
    │   [货箱A]           [货箱B]             │
    │        ╲             ╱                  │
    │         ╲           ╱                   │
    │          [掩体1]  [掩体2]               │
    │              ↑      ↑                   │
    │           [敌人1] [敌人2]               │
    │              │      │                   │
    │   [货箱C]────┴──────┴─────[货箱D]      │
    │                                         │
    │                        [出口门:上锁]    │
    │                        ★需要钥匙        │
    └─────────────────────────────────────────┘
         ↑
    敌人2掉落钥匙
```

**掩体系统配置：**
| 属性 | 值 |
|------|-----|
| 掩体高度 | 1.2m (覆盖站立玩家) |
| 最小宽度 | 1.5m (允许侧面射击) |
| 可破坏货箱 | 2个 (HP: 50) |
| 破坏后形成缺口 | 可继续射击/穿行 |

**光照配置：**
| 光源 | 类型 | Intensity | Color | 备注 |
|------|------|-----------|-------|------|
| 主光 | Point Light | 1500 lm | #FFE4C4 | 损坏吊灯 |
| 补光 | Rect Light | 500 lm | #87CEEB | 窗户透入 |
| 危险提示 | Point Light | 100 lm | #FF4444 | 敌人接近时闪烁 |

**敌人配置：**
| 敌人 | HP | Damage | 行为 |
|------|-----|--------|------|
| BP_Wanderer_01 | 50 | 10/击 | 货箱后待机，玩家进入后激活 |
| BP_Wanderer_02 | 50 | 10/击 | 货箱后待机，击杀敌人1后愣住1秒 |

### 3.4 地下通道 (Ch01_Underground)

**关卡规格：**
| 属性 | 值 |
|------|-----|
| 网格单元 | Zone_A6 (独立室内关卡) |
| 实际尺寸 | 80m × 8m × 3m |
| 关卡类型 | 室内线性 |
| 敌人类型 | 窥视者 × 1 |

**路径设计：**
```
[仓库地下室入口]
        │
        ↓
┌───────────────────────────────────────────────────────────────┐
│                                                               │
│   [分叉口]──────────[资源房间]                               │
│       │                   ↑                                   │
│       │                   │                                   │
│       ↓                   │                                   │
│   [主通道]                │                                   │
│       │                   │                                   │
│       ↓                   │                                   │
│   ★[窥视者区域]───────────┘                                   │
│       │                                                      │
│       ↓                                                      │
│   [安全点] (自动存档)                                        │
│       │                                                      │
│       ↓                                                      │
│   [灯塔入口]                                                 │
│                                                               │
└───────────────────────────────────────────────────────────────┘
```

**窥视者房间设计（核心教学）：**
```
┌─────────────────────────────────────────────────┐
│              窥视者房间                          │
├─────────────────────────────────────────────────┤
│                                                  │
│   [玩家起点]  ←←←←←←←←←←  [窥视者]             │
│                                                  │
│   空间特征：                                      │
│   ├─ 天花板裂缝 (透光，Raycast演示点)            │
│   ├─ 墙壁旧血迹 (Decal: T_Blood_Old)            │
│   ├─ 地面挣扎痕迹 (Decal: T_Scuff_Marks)        │
│   ├─ 温度降低 (Volume: -5°C)                    │
│   └─ 异常粒子 (Niagara: DarkSparkles)          │
│                                                  │
│   玩家视线管理：                                  │
│   ├─ 入口强制侧身进入                            │
│   ├─ 墙壁"盲道"纹理引导 (渐变深色)              │
│   └─ 足够侧身通过的宽度                          │
│                                                  │
└─────────────────────────────────────────────────┘
```

**窥视者参数：**
| 参数 | 值 | 说明 |
|------|-----|------|
| BP_Type | Peekeeper (不可攻击) | 子弹穿透 |
| 注视理智消耗 | -10/秒 | 直视时触发 |
| 感知范围 | 15m | 超出范围无视玩家 |
| 通过方式A | 关闭手电 + 贴墙绕行 | 推荐，无消耗 |
| 通过方式B | 快速冲刺通过 | 消耗理智-20 |
| 通过方式C | 背对 + 慢慢后退 | 消耗理智-5/秒 |

**分支路径：资源房间：**
| 内容 | 数量 | 备注 |
|------|------|------|
| 手枪弹药 | 24发 | 补偿压力 |
| 医疗包 | 1个 | 稀有 |
| 笔记#2 | 1份 | 研究员录音转录 |
| 旧照片 | 1份 | 隐藏收集品 |

### 3.5 灯塔区域 (Ch01_Lighthouse)

**关卡规格：**
| 属性 | 值 |
|------|-----|
| 网格单元 | Zone_A5 |
| 实际尺寸 | 20m × 20m × 10m |
| 关卡类型 | 垂直关卡 (室内) |

**垂直结构：**
```
                    [观望台]
                    ★第6章解锁
                         │
                    ┌────┴────┐
                    │ 旋转楼梯 │
                    │ (8层螺旋)│
                    └────┬────┘
                         │
                    ┌────┴────┐
                    │ 控制室   │ ← 理智崩溃事件
                    │ ★剧情   │
                    └────┬────┘
                         │
                    ┌────┴────┐
                    │ 底部大厅 │ ← 章节入口
                    └─────────┘
```

**崩溃事件触发序列：**
| 时间 | 事件 | 玩家状态 |
|------|------|---------|
| 0:00 | 控制台启动，无线电杂音 | 可自由移动 |
| 0:10 | 杂音变成低语（无法辨识） | 可自由移动 |
| 0:20 | 灯光闪烁，理智开始下降 | 可自由移动 |
| 0:30 | **强制崩溃**：理智归零 | 控制受限 |
| 0:30-1:00 | 视觉严重扭曲，敌人幻影出现 | 可移动，无法精确瞄准 |
| 1:00 | 低语变成清晰语句："你来了" | 控制恢复 |
| 1:30 | 崩溃结束，理智恢复至30 | 完全恢复控制 |

**崩溃视觉效果（Post Process）：**
| 效果层 | UE5实现 | 强度 |
|--------|---------|------|
| 色差 | Chromatic Aberration | 0.01 → 0.05 |
| 扭曲 | Radial Blur + Lens Distortion | 0 → 0.1 |
| 色彩偏移 | Color Grading LUT (R/G通道分离) | 0 → 0.3 |
| 视野缩小 | Vignette Dynamic | 0 → 0.5 |
| 幻觉叠加 | Niagara: GhostOutlines | Alpha: 0.3 |
| 景深失焦 | Depth of Field | Bokeh Size: 5 → 15 |

**章节永久效果：**
| 效果 | 值 | 触发条件 |
|------|-----|---------|
| 灯塔恐惧症 | 理智恢复速度-50% | 位于灯塔/高处区域 |
| 叙事包装 | 主角对灯塔产生本能恐惧 | - |

---

## 四、HLOD层级设计

### 4.1 HLOD分组策略

```
World Partition > Actors > HLOD Components

Level 1 HLOD (500m-1000m可见):
├─ Building_Clusters
│   └─ 小屋群组: 3-4个建筑 → 1个HLOD Mesh
│
├─ Rock_Formations
│   └─ 悬崖 + 散落岩石
│
└─ Dense_Vegetation
    └─ PCG生成的所有小型植物

Level 2 HLOD (1000m+可见):
├─ District_Merged
│   └─ 小镇中心整体
│
└─ Terrain_Decoration
    └─ 远处树木轮廓
```

### 4.2 HLOD生成配置

```ini
[/Script/HLOD/HLODSettings]
; 合并阈值设置
; 值越高=合并越多=性能越好=视觉精度越低

MinNumberOfActorsToConsider = 4
; 只有4个及以上Actor才会被考虑合并

ScreenSize = 0.4
; HLOD屏幕占比阈值 (0-1)
; 降低此值 = 更远距离显示HLOD

bForceIndirectLighting = false
bConsiderVertexColors = false
```

### 4.3 材质烘焙配置

```cpp
// FHLOdBuildSettings
BuildSettings.bMergeStaticMeshActors = true;
BuildSettings.bCreatePhysicsCollision = false;     // HLOD不需物理
BuildSettings.bGenerateCorrectLightMapUVs = true;  // 保持光照质量
BuildSettings.bMergeHiddenActors = true;           // 包含隐藏Actor
BuildSettings.Threshold = 4.0f;

// 材质策略
BuildSettings.PackagingPolicy = EH LODPackagingPolicy::FullPack;
BuildSettings.BakeScale = 1.0f;
BuildSettings.LODBoundExtension = 0.0f;
```

---

## 五、程序化植被系统

### 5.1 PCG资产清单

```
Content/
└── PCG/
    ├── Graphs/
    │   ├── Beach_Vegetation.graph       // 海滩装饰
    │   ├── Forest_Edges.graph           // 悬崖边缘植被
    │   ├── Town_Debris.graph            // 小镇废弃物
    │   ├── Ruined_Foliage.graph         // 腐蚀植物
    │   └── Deep_Fungi.graph             // 深渊真菌(第5-6章)
    │
    ├── Templates/
    │   ├── Scatter_Surface.pcgtemplate  // 表面散布模板
    │   └── Cluster_Trees.pcgtemplate   // 树木簇状模板
    │
    └── References/
        └── PCG_WorldPartitionHelper.graph // 地形辅助
```

### 5.2 克苏鲁风格植被

| 类型 | 命名 | 特征描述 | Nanite | 数量/m² |
|------|------|---------|--------|--------|
| 腐朽树木 | SM_DeadTree_## | 扭曲、白色菌类附着 | ✅ | 稀疏 |
| 海边杂草 | SM_SeaGrass_## | 蓝灰色、腐烂感 | ✅ | 密集 |
| 黑色藤蔓 | SM_DarkVine_## | 蔓延、吸收光线 | ✅ | 中等 |
| 怪异蘑菇 | SM_CthuluMushroom | 发光/不发光变体 | ✅ | 稀少 |
| 焦黑残骸 | SM_CharredRemains | 火灾后残留 | ✅ | 极稀 |

**黑色藤蔓材质规格：**
```
Material: M_DarkVine
├─ BaseColor: #0A0A0A (几乎纯黑)
├─ Roughness: 0.3 (略带光泽，异常感)
├─ Normal: Subtle organic detail
├─ Emissive: 可选发光点 (#1A0A2E 微弱紫色)
└─ Subsurface: 低强度 (#1A0A2E) - 有机生物感
```

### 5.3 PCG Graph 示例：Beach_Vegetation

```
┌─────────────────────────────────────────────────────────────┐
│              PCG Graph: Beach_Vegetation                    │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│  [Landscape] ──→ [Get Surface Properties]                    │
│                      │                                        │
│                      ├─→ [Filter by Slope] → [Angle < 15°]   │
│                      │                                        │
│                      └─→ [Distance To Path] → [> 1m]        │
│                                                              │
│  [Float: Density] ──→ [Scatter Points]                       │
│         │                    │                                │
│         │              ┌─────┴─────┐                         │
│         │              │           │                         │
│         │        [浮木层]    [海草层]    [石块层]            │
│         │             │          │          │                │
│         │        [Rot: Random]  [Align: On]  [Scale: 0.1-0.3] │
│         │             │          │          │                │
│         │             └──────────┴──────────┘                │
│         │                     │                               │
│         │                     ↓                               │
│         │              [Spawn Actors]                          │
│         │                     │                               │
│         │              ┌─────┴─────┐                         │
│         │              │ SM_Driftwood_## │                  │
│         │              │ SM_SeaGrass_##  │                  │
│         │              │ SM_Pebble_##     │                  │
│         │              └─────────────────┘                   │
│         │                                                       │
│  [Terrain Layer] ──→ [Sample Height]                          │
│         │                    │                                 │
│         │                    └─→ [Set Z Location]             │
│         │                                                       │
└─────────────────────────────────────────────────────────────┘
```

---

## 六、性能优化方案

### 6.1 渲染器配置

```ini
[/Script/Engine.RendererSettings]
; Nanite配置
r.Nanite=1
r.Nanite.AllowTessellation=0
r.Nanite.ProxyGeometry=1

; Lumen配置 (GTX 1060兼容)
r.Lumen.Enable=1
r.Lumen.HardwareRayTracing=0
r.Lumen.SoftGlobalIllumination=1
r.Lumen.SoftShadowQuality=2

; Virtual Texture配置
r.VirtualTexture=1
r.VirtualTextureNonCached=0

; 阴影配置
r.Shadow.Virtual.Enable=1
r.Shadow.Cached=1

[/Script/Engine.GarbageCollectionSettings]
gc.MaxObjectsNotConsideredByGC=1
gc.SizeOfPermanentObjectPool=0

[/Script/EngineSettings.GameMapsSettings]
; World Partition设置
p.WorldPartitionLoaderDefAuthoringBounds=(-4096,-4096,0,4096,4096,2048)
```

### 6.2 流式预算配置

```
World Partition > Grid Settings

Cell Size: 128m
├─ 优势: 平衡流式精度与Actor数量
├─ 劣势: 边界穿越可能产生轻微卡顿
└─ 优化: 关键Gameplay元素放在Always Loaded

Loading Range:
├─ DesiredRoughLoadRange: 5000 (cm)
├─ MinDesiredLoadRange: 2500 (cm)
└─ MaxSkipDistanceTraveled: 1500 (cm)
```

### 6.3 性能监控清单

| 指标 | 目标值 | GTX 1060基准 | 监控工具 |
|------|-------|-------------|---------|
| FPS | 稳定60fps | 30-45fps | Stat FPS |
| Draw Calls | < 400 | < 500 | Stat RHI |
| Nanite Triangles | < 16M | < 10M | GPU Visualizer |
| GPU Memory | < 4GB | < 3GB | MemReport |
| 流式卡顿 | < 16ms | < 20ms | Unreal Insights |
| Nanite Cull | 98%+ | 95%+ | GPU Visualizer |

---

## 七、环境美术执行标准

### 7.1 地形材质分层规范

```
Master Material: M_Landscape_Base

├─ Layer 1: 基础沙滩/泥土
│   ├─ Albedo: T_Sand_Base
│   ├─ Normal: T_Sand_Base_N
│   └─ UVScale: 1.0
│
├─ Layer 2: 岩石
│   ├─ Albedo: T_Rock_Base
│   ├─ Normal: T_Rock_Base_N
│   └─ UVScale: 0.5
│
├─ Layer 3: 植被混合 (RVT采样)
│   └─ Runtime Virtual Texture
│
└─ Layer 4: 侵蚀/污渍
    └─ Detail Map

RVT Runtime Texture Settings:
├─ Size: 4096 × 4096
├─ Format: RGBA16F
├─ Update Mode: When Moved (性能优化)
└─ Compression: NoCompression
```

### 7.2 灯光氛围配置矩阵

| 章节 | 时间 | 主色调 | 辅色调 | 危险暗示 | Lumen Quality |
|------|------|--------|--------|---------|---------------|
| 第1章 | 黎明前 | #1A2633 (冷蓝灰) | #3D5A73 | 红色点光源 | Medium |
| 第2章 | 黄昏 | #4A3728 (暖棕) | #8B7355 | 橙色区域 | Medium |
| 第3章 | 深夜 | #0A1520 (深蓝黑) | #1A3A5C | 紫色异常 | Low |
| 第4章 | 深夜 | #150A20 (深紫黑) | #2A1A3C | 无光源 | Low |
| 第5章 | 永恒黑暗 | #050510 (近黑) | #0A1A2A | 生物发光 | Off |
| 第6章 | 海底 | #0A2030 (发光青) | #1A4050 | 生物发光 | Off |

### 7.3 体积雾配置

```
全局 Exponential Height Fog:
├─ Fog Density: 0.002
├─ Fog Height Falloff: 0.5
├─ Fog Height Offset: 0.0
├─ Fog Color: #1A2633 (深蓝灰)
├─ Apply To Translucent: True
└─ Scattering Distribution: 0.0

局部体积雾配置:
┌─────────────────┬──────────┬──────────┬──────────────┐
│ 区域            │ Density   │ Direction│ 特效         │
├─────────────────┼──────────┼──────────┼──────────────┤
│ 灯塔区域        │ 0.05     │ 向上漂移 │ 青色发光粒子 │
│ 窥视者房间      │ 0.03     │ 静止     │ 暗紫闪烁     │
│ 深渊入口        │ 0.10     │ 向上流动 │ 黑色烟雾     │
│ 海底遗迹        │ 0.15     │ 多方向   │ 发光浮游生物 │
└─────────────────┴──────────┴──────────┴──────────────┘
```

### 7.4 窥视者专用效果

```hlsl
// M_Peekeeper_Effect (屏幕后处理)
// 触发条件: 玩家视线 < 30°角朝向窥视者

Shader Properties:
├─ _SanityDrain: 理智消耗速率
├─ _WatchAngle: 触发角度阈值 (30°)
├─ _DistortionRadius: 扭曲半径 (屏幕百分比 0.3)
├─ _EdgeColor: 边缘颜色 (#3A0A0A 深红)
└─ _DistortionStrength: 扭曲强度 (0 → 1)

Effect Stack:
├─ 1. 径向扭曲 (Center保持, Edge拉伸)
├─ 2. 边缘颜色渐变 (向窥视者方向)
├─ 3. 强度随注视时长线性增长
└─ 4. 移开视线后 2-3 秒消退
```

---

## 八、开发里程碑

### Phase 1: 世界骨架 (第1-2周)
- [ ] World Partition 网格配置完成
- [ ] 基础地形雕刻完成 (4km²)
- [ ] 区域边界划分清晰
- [ ] 流式测试无卡顿

### Phase 2: 第1章垂直切片 (第3-4周)
- [ ] 海滩 → 小屋群 → 仓库 → 地下通道 → 灯塔 完整流程
- [ ] 2个敌人类型可用
- [ ] 核心玩法循环可用
- [ ] 性能基准达标

### Phase 3: 美术填充 (第5-8周)
- [ ] Nanite资产库建立 (建筑、岩石、植被)
- [ ] PCG程序化填充完成
- [ ] HLOD生成完成
- [ ] 灯光氛围设置完成

### Phase 4: 系统集成 (第9-12周)
- [ ] 理智系统完整集成
- [ ] 窥视者机制完整
- [ ] 崩溃事件完整效果
- [ ] 完整音效集成

---

## 九、测试检查清单

### 9.1 流式测试
- [ ] 跑步穿越区域边界无卡顿 (>16ms)
- [ ] 所有区域可正常加载/卸载
- [ ] HLOD切换无视觉跳变
- [ ] Nanite正确剔除远处物体

### 9.2 性能测试 (GTX 1060)
- [ ] 复杂场景稳定 30fps+
- [ ] Draw Calls < 500
- [ ] GPU Memory < 3GB
- [ ] 无显存溢出

### 9.3 关卡功能测试
- [ ] 所有区域可正常进入和退出
- [ ] 所有收集品可拾取
- [ ] 所有敌人行为正确
- [ ] 窥视者机制教学正确传达

---

*文档版本：0.1*
*创建日期：2026-04-18*
*虚幻世界构建者：UnrealWorldBuilder*
*关联文档：GDD_叙事大纲.md、GDD_传说架构.md、GDD_技术美术优化方案.md、GDD_第1章_完整关卡设计.md*
