# 《我在江城逛逛》IWalkInJiangcheng

一款以江城/武汉城市气质为灵感的开放世界驾驶漫游游戏。

## 项目结构

```
IWalkInJiangcheng/
  README.md
  AGENTS.md              # 项目规则和开发指南

  Docs/                  # 设计文档
    GDD.md               # 游戏设计文档
    TechDesign.md        # 技术设计文档
    CityStyleBible.md    # 城市风格指南
    AssetNaming.md       # 资产命名规范
    Milestones.md        # 里程碑计划
    PerformanceBudget.md # 性能预算

  UnrealProject/         # UE5 项目
    IWalkInJiangcheng.uproject
    Source/              # C++ 源码
    Content/             # 资产和关卡

  Tools/                 # 工具链
    Blender/
    UnrealPython/
    AssetValidation/
    ImportPipeline/
    BatchLOD/
```

## 技术栈

- Unreal Engine 5.x
- C++ (核心系统)
- Blueprint (配置、UI、动画)
- PCG Framework (程序化生成)
- World Partition (大世界流送)

## 当前阶段

v0.1 — 基础项目搭建完成，C++ 骨架代码已编写

## 已创建 C++ 类

| 模块 | 类 | 状态 |
|------|-----|------|
| Core | IJGameMode, IJGameInstance, IJGlobalConfig | ✅ |
| Character | IJPlayerCharacter | ✅ |
| Vehicle | IJDriveableVehicleBase, IJVehicleEnterExitComponent, IJVehicleSeatComponent | ✅ |
| RoadSystem | IJRoadSplineActor | ✅ |
| Traffic | IITrafficVehicleAI, IITrafficLightController | ✅ |
| Pedestrian | IIPedestrianCharacter | ✅ |
| Weather | IIWeatherManager | ✅ |
| TimeOfDay | IITimeOfDayManager | ✅ |

## 下一步

1. 在 UE5 编辑器中打开 `.uproject` 文件，编译 C++
2. 创建 Blueprint 派生类（BP_PlayerCharacter, BP_DriveableCar_Sedan 等）
3. 制作 Test_Vehicles 测试地图，验证上下车流程
4. 按里程碑推进 v0.2（能开）→ v0.3（有街）→ ... → v1.0 MVP

## 不做

- 任务系统、剧情、警察、战斗
- 多人联机
- 真实武汉1:1复刻

## 目标

让玩家能在江城里舒服地逛。
