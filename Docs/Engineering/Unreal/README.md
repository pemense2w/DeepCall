# DEEP CALL — Unreal 文档入口

这个目录现在只负责 Unreal 方向的工程说明，不再混放源码或 Blueprint 操作文档。

## 当前结构

```text
Docs/Engineering/
├── Unreal/
│   ├── README.md
│   └── DEEP_CALL_虚幻架构文档.md
├── Blueprints/
│   └── BP_Implementation_Guide.md
└── CppDrafts/
    ├── README.md
    └── DeepCall/
```

## 你应该怎么理解当前仓库

- `Content/` 是现有可打开工程的资产区
- `Config/` 是工程配置
- `Docs/Engineering/CppDrafts/DeepCall/` 是 C++ 草案，不是正式模块
- `Docs/Engineering/Blueprints/BP_Implementation_Guide.md` 是 Blueprint 落地参考
- `DEEP_CALL_虚幻架构文档.md` 是设计层的 Unreal 架构说明

## 当前判断

DeepCall 现在已经完成了文件分层，但还没有完成 C++ 工程化接入。

这意味着：

- UE 项目本体可以继续作为 Blueprint/资产工程使用
- 设计文档已经脱离 `Content/`
- C++ 草案被保留下来，但不会误导为“已经接线完成”

## 推荐阅读顺序

1. `DEEP_CALL_虚幻架构文档.md`
2. `../Blueprints/BP_Implementation_Guide.md`
3. `../CppDrafts/README.md`
4. `../../Chapters/Chapter1/README.md`

## 下一步工程化重点

1. 为项目创建正式 `Source/DeepCall/`
2. 增加 `Build.cs` 和 `Target.cs`
3. 修正 C++ 草案中的 Unreal API、宏和依赖问题
4. 成功生成项目文件并完成首轮编译
