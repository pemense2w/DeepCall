# 第1章音频事件表：抵达（Arrival）

## 1. 文档目标

本文件把第1章的音频需求收敛到章节级事件表，供 Sound Designer、Technical Sound 和关卡蓝图直接接线。

实现优先使用 UE5 原生音频链路：

- Sound Cue：常规环境与交互
- MetaSound：低频、异象、无线电杂音、窥视者存在感
- Sound Mix / Submix：理智系统混音

---

## 2. 本章音频状态

| 状态名 | 用途 | 主导听感 |
|------|------|------|
| `C1_Explore` | 海滩、小屋群平缓探索 | 空旷、潮湿、留白 |
| `C1_Suspense` | 异象前后、未知压迫 | 低频增强、细节收紧 |
| `C1_Combat` | 小屋交火、仓库战斗 | 打击感、近距离压迫 |
| `C1_Watcher` | 窥视者区域 | 持续低频、耳边压力 |
| `C1_Breakdown` | 灯塔崩溃 | 失真、心跳、语义碎片 |
| `C1_Relief` | 安全屋 | 暂时稳定，但不真正安全 |

---

## 3. 区域事件表

## 3.1 海滩（0-3分钟）

| 事件ID | 触发 | 音频内容 | 实现建议 |
|------|------|------|------|
| `A_C1_Beach_AmbStart` | BeginPlay | 海浪、风声、远低频 | 2D 环境底床 + 3D 海浪点位 |
| `A_C1_Beach_Wake` | 玩家恢复控制 | 近距离呼吸、衣物湿水声 | One-shot |
| `A_C1_Beach_LetterPickup` | 拾取第一封信 | 纸张翻动、轻微高频抽离 | Sound Cue |
| `A_C1_Beach_TidePool` | 触发潮汐池异象 | 低频重压、短暂水下反相、黑影掠过 | MetaSound + 低频 Submix Send |
| `A_C1_Beach_Exit` | 前往木栈道 | 环境声逐渐收紧 | 淡出 Explore，推进到 Huts |

## 3.2 小屋群（3-8分钟）

| 事件ID | 触发 | 音频内容 | 实现建议 |
|------|------|------|------|
| `A_C1_Huts_AmbStart` | 进入小屋群 | 风穿空屋、门窗轻撞、木板远处吱呀 | 多点位 3D 循环 |
| `A_C1_Huts_Diary` | 阅读日记 | 房间底噪短暂压暗 | Ducking Narration Bus |
| `A_C1_Huts_WandererIdle` | 敌人存活时 | 沉重呼吸、拖步、湿衣摩擦 | 附着在敌人角色上 |
| `A_C1_Huts_WandererAlert` | 被发现 | 一次性呻吟上扬 + Combat 层进入 | 状态切换 |
| `A_C1_Huts_ShotgunPickup` | 拾取霰弹枪 | 金属重量感、短促“获得”提示 | One-shot |

## 3.3 码头仓库（8-12分钟）

| 事件ID | 触发 | 音频内容 | 实现建议 |
|------|------|------|------|
| `A_C1_Warehouse_Amb` | 进入仓库 | 金属回响、远处滴水、电流残响 | 室内卷积混响 |
| `A_C1_Warehouse_Practice` | 射击木箱 | 清晰弹道反馈、木箱碎裂 | 命中材质分层 |
| `A_C1_Warehouse_Combat` | 战斗开始 | Combat 层切入、低频鼓点 | 节拍同步淡入 |
| `A_C1_Warehouse_Enemy1Death` | 第一个敌人死亡 | 音乐空一拍，给玩家喘口气 | Combat 里预留 Break |
| `A_C1_Warehouse_KeyDrop` | 掉钥匙 | 金属落地强调 | 3D one-shot |
| `A_C1_Warehouse_Manifest` | 阅读货物清单 | 轻微无线电干扰底床 | 暗示研究机构线索 |

## 3.4 地下通道（12-18分钟）

| 事件ID | 触发 | 音频内容 | 实现建议 |
|------|------|------|------|
| `A_C1_Tunnel_Amb` | 进入地下通道 | 高频衰减、低频闷压、水滴 | 切换 Sound Mix |
| `A_C1_Tunnel_WatcherNear` | 进入窥视者激活距离 | 不可定位的低频存在感 | MetaSound 循环 |
| `A_C1_Tunnel_WatcherGaze` | 直视窥视者 | 耳鸣、心跳、立体声塌缩 | 与理智值联动 |
| `A_C1_Tunnel_DoNotLook` | 首次机制提示 | 极短女声或系统提示 | 可选 UI 音效 |
| `A_C1_Tunnel_Transcript` | 阅读研究员转录 | 杂音、磁带底噪 | 单独录音总线 |
| `A_C1_Tunnel_SafePoint` | 通过窥视者 | 低频明显退场 | 从 `C1_Watcher` 退回 `C1_Suspense` |

## 3.5 灯塔（18-22分钟）

| 事件ID | 触发 | 音频内容 | 实现建议 |
|------|------|------|------|
| `A_C1_Lighthouse_Amb` | 进入灯塔 | 高处风声、结构呻吟、远无线电嗡鸣 | 室内垂直混响 |
| `A_C1_Lighthouse_Photo` | 拾取照片 | 房间底噪瞬间抽离，留一条低频 | 强化发现感 |
| `A_C1_Lighthouse_Console` | 互动控制台 | 电流、继电器、无线电碎片 | MetaSound |
| `A_C1_Lighthouse_BreakStart` | 崩溃触发 | 心跳进入、低语分层、音乐断裂 | 切换到 `C1_Breakdown` |
| `A_C1_Lighthouse_BreakLoop` | 崩溃期间 | 失真浪涌、童年溺水碎片、反向残响 | 循环层 + 随机片段 |
| `A_C1_Lighthouse_Voice` | 崩溃后语音 | “你来了”“我一直在等你” | 幻觉 Bus，带反向尾音 |
| `A_C1_Lighthouse_Letter` | 读取第二封信 | 背景回到可读状态，但保留轻微耳鸣 | Relief 前过渡 |

## 3.6 安全屋（22-25分钟）

| 事件ID | 触发 | 音频内容 | 实现建议 |
|------|------|------|------|
| `A_C1_Safehouse_Amb` | 进入安全屋 | 木屋室内低风、短暂暖感 | `C1_Relief` |
| `A_C1_Safehouse_Save` | 存档 | 简洁、克制、不游戏化过强 | UI One-shot |
| `A_C1_Safehouse_Radio_1` | 第1次互动 | 纯杂音 | MetaSound |
| `A_C1_Safehouse_Radio_2` | 第2次互动 | 杂音里出现模糊人声 | 加带通滤波 |
| `A_C1_Safehouse_Radio_3` | 第3次互动 | 可辨语句后中断 | 远距离、衰减严重 |
| `A_C1_Safehouse_Window` | 远眺城镇 | 远处异常低频光柱感 | 章节尾钩子 |
| `A_C1_Safehouse_End` | 离开章节 | 音乐动机收束并保持未完成感 | 连接第2章 |

---

## 4. 叙事语音清单

## 4.1 必录旁白

- 海滩醒来 1 句
- 潮汐池异象后 4 句
- 小屋群进入 3 句
- 首次遭遇游荡者 2 句
- 仓库战斗后 5 句
- 窥视者遭遇 4 句
- 灯塔照片与崩溃前后 20+ 句
- 安全屋收尾 8 句

## 4.2 声源类型

| 类型 | 处理方式 |
|------|------|
| 主角内心独白 | 干声为主，极轻房间感 |
| 萨拉信件 | 较近、平静、比旁白更私密 |
| 无线电 | 带通、噪声、动态丢字 |
| 幻觉之声 | 双声道不同步、轻反向残响 |

---

## 5. 理智系统混音

| 理智区间 | 混音处理 | 章节用途 |
|------|------|------|
| 100-70 | 正常环境，不做特殊处理 | 海滩、小屋前段 |
| 70-40 | 轻微高频削减，低频抬升 | 仓库后、通道前段 |
| 40-20 | 立体声变窄，耳鸣偶发 | 窥视者直视、灯塔前兆 |
| 20-0 | 失真、间歇静音、心跳主导 | 灯塔崩溃 |

推荐控制参数：

- `SanityRTPC` 或等价浮点参数：0-100
- `WatcherIntensity`：0-1
- `ChapterTensionState`：Name/Enum

---

## 6. 命名规范

| 类型 | 命名示例 |
|------|------|
| 环境循环 | `SC_C1_Beach_Amb_LP` |
| One-shot | `SFX_C1_KeyDrop_01` |
| MetaSound | `MS_C1_WatcherPresence` |
| Narration | `VO_C1_Narr_045` |
| Radio | `VO_C1_Radio_03` |
| Sound Mix | `SMX_C1_SanityHigh` |
| Submix | `SBX_C1_Breakdown` |

---

## 7. 最低交付清单

- 海滩、仓库、地下通道、灯塔、安全屋 5 套环境声
- 左轮、霰弹枪、木箱碎裂、钥匙落地、纸张翻动
- 游荡者呼吸/呻吟/攻击/死亡
- 窥视者存在感循环 + 注视增强
- 灯塔崩溃一整套事件音频
- 无线电三段内容

---

*文档版本：1.0*  
*创建日期：2026-04-18*  
*关联文档：GDD_音频设计规格.md、GDD_音频实现指南.md、GDD_第1章对话脚本.md、GDD_第1章_UE5实现方案.md*
