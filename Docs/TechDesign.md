# Tech Design Document

## 技术栈

- Unreal Engine 5.x
- C++ (核心系统)
- Blueprint (配置、UI、动画)
- PCG Framework (程序化生成)
- World Partition (大世界流送)

## 架构原则

1. 核心系统优先 C++
2. 可调参数暴露给 Blueprint
3. 内容配置优先 DataAsset / DataTable
4. 地图生产优先程序化工具
5. 不引入大型第三方依赖

## 模块架构

```
Core
  ├── GameInstance
  ├── GameMode
  └── GlobalConfig

Character
  ├── APlayerCharacter (C++)
  ├── UCharacterMovementComponent (C++)
  └── ABP_PlayerCharacter (BP)

Vehicle
  ├── ADriveableVehicleBase (C++)
  ├── UVehicleEnterExitComponent (C++)
  ├── UVehicleSeatComponent (C++)
  ├── UVehicleMovementComponent (C++)
  └── DA_VehicleConfig (DataAsset)

Traffic
  ├── ATrafficVehicleAI (C++)
  ├── ATrafficLightController (C++)
  ├── UTrafficLaneComponent (C++)
  └── DA_TrafficConfig (DataAsset)

Pedestrian
  ├── APedestrianCharacter (C++)
  ├── UPedestrianSpawnComponent (C++)
  └── DA_PedestrianConfig (DataAsset)

RoadSystem
  ├── ARoadSplineActor (C++)
  ├── URoadSplineComponent (C++)
  ├── URoadGenerationComponent (C++)
  └── URoadTypeDataAsset (DataAsset)

CityGeneration
  ├── UBuildingBlockGenerator (C++)
  ├── UStreetPropSpawner (C++)
  └── DT_BuildingStyle (DataTable)

Weather
  ├── AWeatherManager (C++)
  └── DA_WeatherPreset (DataAsset)

TimeOfDay
  ├── ATimeOfDayManager (C++)
  └── DA_TimePreset (DataAsset)

UI
  ├── WBP_InteractionPrompt
  ├── WBP_SpeedDisplay
  ├── WBP_Minimap
  └── WBP_SettingsMenu

Optimization
  ├── UPerformanceStatsPanel
  ├── UHLODGenerator
  └── UDistanceCullingComponent
```

## 数据流

```
DataAsset/DataTable → C++ System → Blueprint Instance
                     ↓
              Editor Utility (预览/调试)
```

## 性能策略

- World Partition 流送
- HLOD 远景合并
- 实例化静态网格
- AI 距离分级更新
- 车辆/行人距离生成回收
- 材质复用
