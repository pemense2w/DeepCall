# DeepCall

DeepCall 是一个基于 Unreal Engine 5 的克苏鲁叙事 FPS 项目仓库。

当前仓库已经整理为三层：

- `Content/` 只保留 Unreal 资产、地图、蓝图和自动生成的外部 Actor 数据
- `Docs/` 存放设计文档、章节文档、UE 落地文档和 C++ 草案
- `Config/` 保留工程配置

## 目录

```text
DeepCall/
├── Config/
├── Content/
│   ├── Characters/
│   ├── FirstPerson/
│   ├── Input/
│   ├── LevelPrototyping/
│   ├── __ExternalActors__/
│   └── __ExternalObjects__/
├── Docs/
│   ├── Design/
│   ├── Chapters/Chapter1/
│   ├── Engineering/
│   │   ├── Blueprints/
│   │   ├── CppDrafts/
│   │   └── Unreal/
│   └── Project/
├── DeepCall.uproject
└── README.md
```

## 先看哪里

- 项目总览：`Docs/Project/项目现状整理.md`
- UE 方向：`Docs/Engineering/Unreal/README.md`
- Blueprint 落地：`Docs/Engineering/Blueprints/BP_Implementation_Guide.md`
- 第1章：`Docs/Chapters/Chapter1/README.md`
- 总体设计：`Docs/Design/`

## 当前判断

- 这个仓库现在是一个可打开的 UE 项目
- `Content/` 内的资产可继续在编辑器内迭代
- `Docs/Engineering/CppDrafts/` 里的 C++ 仍是实现草案，还没有接成正式可编译模块

下一步如果要继续工程化，重点不是再搬文件，而是把 C++ 草案修到可编译，然后再接入正式 `Source/DeepCall/`。
