# Asset Naming Convention - 资产命名规范

## 前缀规则

| 前缀 | 类型 | 说明 |
|------|------|------|
| BP_ | Blueprint | 蓝图类 |
| C_ | Component Blueprint | 组件蓝图包装 |
| DA_ | DataAsset | 数据资产 |
| DT_ | DataTable | 数据表 |
| SM_ | Static Mesh | 静态网格 |
| SK_ | Skeletal Mesh | 骨骼网格 |
| M_ | Material | 材质 |
| MI_ | Material Instance | 材质实例 |
| T_ | Texture | 纹理 |
| NS_ | Niagara System | 粒子系统 |
| WBP_ | Widget Blueprint | UI控件蓝图 |
| LV_ | Level | 关卡 |
| AB_ | Animation Blueprint | 动画蓝图 |
| AC_ | Animation Composite | 动画混合 |
| PH_ | Physics Asset | 物理资产 |
| S_ | Sound | 音效 |
| MP_ | Media Player | 媒体播放器 |

## 命名格式

```
[前缀]_[类别]_[名称]_[变体]
```

## 示例

### 角色
```
BP_PlayerCharacter
SK_PlayerCharacter
AB_PlayerCharacter
DA_PlayerConfig
```

### 车辆
```
BP_DriveableCar_Sedan
BP_DriveableCar_Taxi
BP_DriveableCar_Bus
SM_CarBody_Sedan
DA_VehicleConfig_Sedan
```

### 城市
```
SM_Road_2Lane_Straight
SM_Road_4Lane_Straight
SM_Road_Curve_Left
SM_Sidewalk_01
SM_Building_OldTown_01
SM_Building_Modern_01
SM_Bridge_Main
SM_StreetLight_01
SM_Tree_Plane
SM_Bench_01
SM_Prop_BikeShare
```

### 交通
```
BP_TrafficLight
BP_TrafficVehicle_Sedan
BP_TrafficVehicle_Taxi
DA_TrafficConfig
```

### 行人
```
BP_Pedestrian
SK_Pedestrian_01
DA_PedestrianConfig
```

### 材质
```
M_Asphalt
MI_Asphalt_Wet
MI_Asphalt_Dry
M_Building_Concrete
T_Albedo_Road
T_Normal_Road
```

### UI
```
WBP_InteractionPrompt
WBP_SpeedDisplay
WBP_Minimap
WBP_SettingsMenu
WBP_PauseMenu
```

### 关卡
```
LV_Prototype_500m
LV_Demo_1km
LV_Test_Roads
LV_Test_Traffic
LV_Test_Vehicles
```

## 目录结构对应

资产应放入对应目录，命名与目录保持一致：
```
Content/Vehicles/PlayerVehicles/BP_DriveableCar_Sedan
Content/City/Buildings/SM_Building_OldTown_01
Content/Materials/MI_Asphalt_Wet
```
