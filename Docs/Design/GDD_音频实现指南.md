# DEEP CALL - 音频实现指南

**版本**：1.0
**关联文档**：GDD_音频设计规格.md

---

## 附录A：核心音效制作清单

### A.1 武器音效（按优先级）

#### 左轮手枪（最高优先级）
| 音效名称 | 时长 | 描述 | 制作备注 |
|---------|------|------|---------|
| Revolver_Fire_01~05 | 0.3s | 枪击声（5个变体） | 分层：击发声+枪口冲击+机械声 |
| Revolver_ShellDrop | 0.5s | 空弹壳落地 | 金属碰撞+地板撞击 |
| Revolver_Reload | 1.2s | 换弹声 | 弹巢旋转+子弹落入 |
| Revolver_Hammer | 0.1s | 空仓击锤声 | 清脆的金属空击 |
| Revolver_Cock | 0.2s | 上膛声 | 拉机柄动作 |

#### 霰弹枪
| 音效名称 | 时长 | 描述 |
|---------|------|------|
| Shotgun_Fire_01~04 | 0.4s | 霰弹爆发声（4个变体） |
| Shotgun_Pump | 0.8s | 泵动声 | 金属摩擦+机械撞击 |
| Shotgun_ShellIn | 0.3s | 子弹装入 | 金属滑入声 |
| Shotgun_Empty | 0.15s | 空仓声 | 拉机柄空拉 |

#### 信号枪
| 音效名称 | 时长 | 描述 |
|---------|------|------|
| Flare_Fire | 0.5s | 发射声 | 气体释放+弹道声 |
| Flare_Burn | 3.0s | 燃烧声（循环） | 火焰持续燃烧 |
| Flare_Ignite | 0.8s | 点燃过程 | 初始点燃→持续燃烧 |
| Flare_Extinguish | 1.0s | 熄灭声 | 火焰减弱 |

### A.2 脚步声清单（按材质）

| 材质 | 脚步变体 | 跑步变体 | 跳跃落地 | 特殊 |
|------|---------|---------|---------|------|
| 木板（实心） | 6 | 4 | 2 | - |
| 木板（空心） | 4 | 3 | 2 | 更空洞 |
| 混凝土 | 4 | 3 | 2 | 沉闷 |
| 沙地 | 4 | 3 | 1 | 柔和 |
| 金属板 | 6 | 4 | 2 | 回响强 |
| 金属格栅 | 4 | 3 | 2 | 空洞 |
| 玻璃碎片 | 2 | 2 | 1 | 破碎感 |
| 水坑（浅） | 3 | 2 | 1 | 水花 |
| 水坑（深） | 2 | 2 | 1 | 沉闷溅水 |
| 植被/草地 | 4 | 3 | 1 | 沙沙声 |
| 楼梯（木） | 4 | 3 | 2 | 升降感 |
| 楼梯（金属） | 6 | 4 | 2 | 回响 |

### A.3 环境交互音

#### 门
| 类型 | 开门 | 关门 | 撞击 | 嘎吱 |
|------|------|------|------|------|
| 木门（轻） | 0.8s | 0.6s | 0.3s | 3个变体 |
| 木门（重） | 1.2s | 0.8s | 0.4s | 3个变体 |
| 金属门 | 1.0s | 0.7s | 0.3s | 2个变体 |
| 铁门（锈） | 1.5s | 1.0s | 0.5s | 4个变体 |

#### 容器
| 类型 | 打开 | 翻动 | 关闭 | 破坏 |
|------|------|------|------|------|
| 木箱 | 0.5s | 0.8s | 0.4s | 2个变体 |
| 金属箱 | 0.6s | 0.5s | 0.5s | 2个变体 |
| 抽屉 | 0.7s | 1.0s | 0.6s | - |
| 橱柜 | 0.8s | 1.2s | 0.7s | 2个变体 |

#### 特殊交互
| 音效名称 | 时长 | 备注 |
|---------|------|------|
| Lever_Pull | 0.5s | 拉杆操作 |
| Switch_Click | 0.1s | 开关切换 |
| Button_Press | 0.15s | 按钮按下 |
| Padlock_Open | 0.8s | 锁打开 |
| Chain_Rattle | 1.5s | 链条晃动（循环） |
| Trap_Trigger | 0.3s | 陷阱触发 |
| Trap_Activate | 变体 | 陷阱效果音 |

### A.4 敌人声音

#### 游荡者（Wanderer）
| 音效名称 | 触发条件 | 时长 |
|---------|---------|------|
| Wanderer_Breathing_Idle | 静止时呼吸 | 2s（循环） |
| Wanderer_Breathing_Alert | 发现玩家时 | 2s（循环） |
| Wanderer_Footstep | 移动时 | 0.4s |
| Wanderer_Moan_01~03 | 随机呻吟 | 1-3s |
| Wanderer_Attack | 攻击时 | 0.5s |
| Wanderer_Death | 死亡时 | 1.5s |

#### 追逐者（Chaser）
| 音效名称 | 触发条件 | 时长 |
|---------|---------|------|
| Chaser_Approach | 远距离接近 | 2s（循环） |
| Chaser_Charge | 冲刺时 | 1s（循环） |
| Chaser_Attack | 攻击时 | 0.3s |
| Chaser_Death | 死亡时 | 1s |

#### 窥视者（Watcher）
| 音效名称 | 描述 | 时长 |
|---------|------|------|
| Watcher_Presence | "存在感"音效 | 持续低频 |
| Watcher_Proximity | 靠近时增强 | 动态 |

---

## 附录B：音乐段落规划

### B.1 第1章音乐结构

**探索主题：孤立（Isolation）**
```
结构：Intro(A) → Main(B) → Bridge(C) → MainReturn(B') → Outro(A')

A (0:00-0:16) - 孤立动机
  - 单音（钢琴/合成器）+ 长延音
  - 极简，暗示不安

B (0:16-1:00) - 主探索层
  - 基础打击乐进入（远、低）
  - 弦乐铺垫（上升趋势）
  - 低频脉动（深海之声）

C (1:00-1:16) - 过渡桥段
  - 动机变形/拉伸
  - 紧张度准备

B' (1:16-2:00) - 主探索层回归
  - 更丰富的变奏
  - 可叠加更多层

A' (2:00-2:16) - 尾声
  - 回归极简
  - 为下一次循环准备
```

### B.2 战斗主题：追踪（Hunt）

```
结构：Hit(A) → Build(B) → Climax(C) → Release(D)

A (战斗开始，0:00-0:08)
  - 快速打击乐切入
  - 主题动机片段

B (构建，0:08-0:24)
  - 紧张度上升
  - 更多打击乐层
  - 弦乐加入

C (高潮，0:24-0:40)
  - 完整编排
  - 主题动机完整呈现
  - 最高紧张度

D (释放，0:40-0:56)
  - 紧张度下降准备
  - 打击乐逐渐淡出
```

---

## 附录C：理智系统音频预设

### C.1 FMOD理智处理预设

```markdown
## 理智值 100-80%（正常）
- 无处理
- 音频清晰

## 理智值 80-60%（轻度）
- 高频 Shelf Cut (>8kHz): -2dB
- 轻微环境音距离感增加

## 理智值 60-40%（中度）
- 高频 Shelf Cut (>6kHz): -5dB
- 低频 Bell Boost (100Hz): +2dB
- 添加 DeepSound 底层（30Hz，-30dB，循环）

## 理智值 40-20%（高度）
- 高频 Shelf Cut (>4kHz): -8dB
- 低频 Bell Boost (80Hz): +4dB
- Chorus Effect: Rate 0.2, Depth 0.3
- DeepSound 增强（30Hz，-20dB）

## 理智值 20-0%（崩溃边缘）
- 高频 Shelf Cut (>2kHz): -12dB
- 低频 Bell Boost (60Hz): +6dB
- Flanger Effect: Rate 0.1, Depth 0.8
- DeepSound 主导（30Hz，-12dB）
- 随机静音片段（每5秒0.2秒静音）

## 理智崩溃（0%）
- 所有处理达到极端
- Randomizer: 音高漂移±5%
- Distortion: 轻微过载
- 幻听层激活（模糊人声片段）
```

---

## 附录D：混响预设值

### D.1 详细混响参数

```markdown
## Beach（海滩）
  - Decay Time: 0.8s
  - Pre-Delay: 20ms
  - Diffusion: 30%
  - High Frequency Decay: 1.0
  - Low Frequency Decay: 1.2
  - Wet/Dry: 15%
  - Character: 自然、开阔、略带沙质感

## Small_Wood（小型木结构室内）
  - Decay Time: 1.2s
  - Pre-Delay: 25ms
  - Diffusion: 45%
  - High Frequency Decay: 0.8
  - Low Frequency Decay: 1.1
  - Wet/Dry: 30%
  - Character: 温暖、亲切、略带空洞

## Large_Concrete（大型混凝土建筑）
  - Decay Time: 2.5s
  - Pre-Delay: 35ms
  - Diffusion: 60%
  - High Frequency Decay: 0.7
  - Low Frequency Decay: 1.3
  - Wet/Dry: 45%
  - Character: 冰冷、空旷、不友好

## Metal_Room（金属房间）
  - Decay Time: 1.0s
  - Pre-Delay: 15ms
  - Diffusion: 70%
  - High Frequency Decay: 0.9
  - Low Frequency Decay: 0.9
  - Wet/Dry: 40%
  - Character: 尖锐、反射、回响丰富

## Cave（洞穴）
  - Decay Time: 3.5s
  - Pre-Delay: 50ms
  - Diffusion: 50%
  - High Frequency Decay: 0.6
  - Low Frequency Decay: 1.4
  - Wet/Dry: 55%
  - Character: 深邃、神秘、压抑

## Deep_Sea（深海遗迹）
  - Decay Time: 5.0s
  - Pre-Delay: 80ms
  - Diffusion: 40%
  - High Frequency Decay: 0.4
  - Low Frequency Decay: 1.6
  - Wet/Dry: 75%
  - Character: 极端深邃、水压感、无法逃脱

## Underwater（水下）
  - Decay Time: 2.0s
  - Pre-Delay: 30ms
  - Diffusion: 35%
  - High Frequency Decay: 0.3
  - Low Frequency Decay: 1.5
  - Wet/Dry: 85%
  - Character: 阻隔、沉闷、隔离文件末尾
```

---

*此文档为 GDD_音频设计规格.md 的补充，提供实操层面的细节。*
