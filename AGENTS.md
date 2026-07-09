# AGENTS.md

# 项目名称：《我在江城逛逛》

## 1. 项目定位

《我在江城逛逛》是一款以“江城 / 武汉城市气质”为灵感的开放世界驾驶漫游游戏。

本项目不是 GTA 复刻，不做真实武汉 1:1 还原，不做任务、不做警察、不做剧情、不做战斗。第一阶段目标是做出一个可以自由走路、开车、看江景、过桥、穿街巷、逛商圈、感受城市氛围的开放世界 Demo。

核心体验是：

* 玩家可以在城市里自由走路。
* 玩家可以上车、下车、驾驶车辆。
* 城市有道路、桥梁、江边、老街、住宅区、现代商圈、湖边或公园。
* 城市中有基础车流和行人。
* 城市有昼夜、天气、灯光和环境音。
* 游戏重点是“逛”和“开车”，不是任务驱动。

项目关键词：

```text
江
桥
街
车
人
雨夜
老城
商圈
江滩
高架
烟火气
```

---

## 2. 当前阶段目标

当前阶段只做 MVP，不做完整游戏。

MVP 目标：

```text
完成一个 1km² 左右的江城风格城市区域。
玩家可以在该区域中自由步行和驾驶。
地图中包含江边路、桥头、老街、住宅区、现代商圈和基础道路网络。
城市中有基础 AI 车流、基础行人、红绿灯、昼夜、雨天和城市音效。
```

第一阶段不要追求内容大，而是追求：

```text
能走
能开
有城市味
有江城味
能扩展
能打包展示
性能稳定
```

---

## 3. 明确不做的内容

除非项目负责人明确要求，否则不要实现以下系统：

```text
任务系统
主线剧情
支线剧情
警察系统
通缉系统
战斗系统
枪械系统
帮派系统
复杂 NPC 对话
复杂经济系统
多人联机
大型室内探索
真实武汉 1:1 地图复刻
真实地图数据导入
```

如果某个功能会把项目方向带向 GTA 复刻，请暂停并提醒用户确认。

---

## 4. 技术栈

默认技术栈：

```text
Unreal Engine 5
C++
Blueprint
UE Editor Utility
UE Python
PCG Framework
World Partition
Blender
Git
Cursor
Codex
```

开发原则：

```text
核心系统优先 C++
可调参数暴露给 Blueprint
内容配置优先 DataAsset / DataTable
地图生产优先程序化工具
普通建筑程序化生成
重点地标手工制作
不要引入大型第三方依赖
每个功能必须可测试
每次修改必须说明影响范围
```

---

## 5. 推荐项目目录

建议项目结构如下：

```text
IWalkInJiangcheng/
  AGENTS.md

  Docs/
    GDD.md
    CityStyleBible.md
    TechDesign.md
    MapZones.md
    AssetNaming.md
    Milestones.md
    PerformanceBudget.md

  UnrealProject/
    Source/
      IWalkInJiangcheng/
        Core/
        Character/
        Vehicle/
        Traffic/
        Pedestrian/
        CityGeneration/
        RoadSystem/
        Weather/
        TimeOfDay/
        Interaction/
        UI/
        Optimization/
        SaveGame/

    Content/
      Maps/
        Prototype_500m/
        Demo_1km/
        Test_Roads/
        Test_Traffic/
        Test_Vehicles/

      City/
        Roads/
        Bridges/
        Buildings/
        Props/
        Vegetation/
        Signs/
        Landmarks/
        StreetVendors/

      Vehicles/
        PlayerVehicles/
        TrafficVehicles/

      Characters/
        Player/
        Pedestrians/

      Materials/
      UI/
      Audio/
      PCG/
      DataAssets/

  Tools/
    Blender/
    UnrealPython/
    AssetValidation/
    ImportPipeline/
    BatchLOD/
```

如果目录不存在，可以先创建必要目录，但不要一次性创建大量空文件。

---

## 6. 模块划分

### 6.1 Core

负责项目基础类型、全局配置、通用工具类。

不要把具体玩法逻辑塞进 Core。

---

### 6.2 Character

负责玩家角色。

第一阶段只需要：

```text
走路
跑步
跳跃
第三人称镜头
靠近车辆交互
上车
下车
```

不要实现战斗、武器、复杂动作。

---

### 6.3 Vehicle

负责玩家车辆和基础驾驶。

第一阶段车辆功能：

```text
油门
刹车
转向
倒车
手刹
车灯
喇叭
碰撞
上车
下车
车辆镜头
```

优先做一辆小汽车，之后再做出租车、电动车、公交车。

---

### 6.4 Traffic

负责 AI 车流。

第一阶段交通目标：

```text
AI 车沿车道 spline 行驶
红灯停车
绿灯通行
前方有车减速
路口简单转向
玩家附近生成车辆
远离玩家后回收车辆
```

不要做复杂驾驶决策，不要做警车追逐。

---

### 6.5 Pedestrian

负责行人。

第一阶段行人目标：

```text
沿人行道行走
在斑马线等待
随机停留
播放简单 idle 动画
靠近玩家时避让
商业街和江边有基础人流
```

不要做复杂对话和任务。

---

### 6.6 RoadSystem

负责道路生成和道路数据。

关键系统：

```text
RoadSplineGenerator
SidewalkGenerator
CrosswalkGenerator
TrafficLaneGenerator
StreetPropSpawner
```

道路系统是项目地基，优先级很高。

---

### 6.7 CityGeneration

负责普通城市街区生成。

关键系统：

```text
BuildingBlockGenerator
FacadeVariationSystem
StreetBlockGenerator
PropScatterSystem
SignboardGenerator
```

普通建筑应该程序化生成，重点地标手工制作。

---

### 6.8 Weather / TimeOfDay

负责时间和天气。

第一阶段需要：

```text
白天
黄昏
夜晚
晴天
阴天
小雨
雨天地面反光
夜晚灯光
```

---

### 6.9 UI

第一阶段只需要：

```text
交互提示
速度显示
基础小地图
设置菜单
暂停菜单
```

不要做复杂任务 UI。

---

### 6.10 Optimization

负责性能相关工具和规则。

需要考虑：

```text
World Partition
HLOD
LOD
实例化
AI 远近分级
车辆和行人生成回收
材质复用
远景低模
性能统计面板
```

---

## 7. 城市设计原则

城市不是 1:1 武汉，而是“江城气质浓缩版”。

核心城市结构：

```text
一条大江
一座或多座桥
江边道路
老街区
住宅区
现代商圈
湖边或公园
高架或立交
码头或轮渡元素
```

第一张地图推荐区域：

```text
江边路
桥头
老街
住宅区
现代商业街
小公园或湖边
高架入口
```

城市气质关键词：

```text
潮湿
雨夜
江风
灯光
烟火气
老小区
早餐摊
公交站
树荫
电线杆
共享单车
高架
桥梁
江面反光
```

不要一开始追求真实大地图。优先做 500m × 500m 样板区，再扩到 1km²。

---

## 8. 资产规范

资源命名建议：

```text
BP_     Blueprint
C_      C++ Class Wrapper / Component Blueprint
DA_     DataAsset
DT_     DataTable
SM_     Static Mesh
SK_     Skeletal Mesh
M_      Material
MI_     Material Instance
T_      Texture
NS_     Niagara System
WBP_    Widget Blueprint
LV_     Level
```

示例：

```text
BP_PlayerCharacter
BP_DriveableCar_Sedan
BP_TrafficLight
BP_RoadSplineActor
SM_Road_2Lane_Straight
SM_Sidewalk_01
MI_Asphalt_Wet
DA_TrafficVehicleConfig
DT_BuildingStyle_OldTown
```

资产目录必须清晰，不要把所有东西放在 Content 根目录。

---

## 9. 代码规范

### 9.1 基本原则

```text
功能要小而清晰
不要一次性大改多个模块
不要写死参数
参数尽量暴露给编辑器
配置优先使用 DataAsset / DataTable
避免循环依赖
避免把临时代码提交到核心类
```

### 9.2 C++ 原则

核心系统优先使用 C++。

每个系统建议包含：

```text
Actor
Component
DataAsset
Subsystem 或 Manager
必要的 Blueprint 派生类
```

例如车辆上下车系统：

```text
UVehicleEnterExitComponent
ADriveableVehicleBase
APlayerCharacter
UVehicleSeatComponent
UVehicleInteractionDataAsset
```

### 9.3 Blueprint 原则

Blueprint 用于：

```text
配置参数
绑定资源
调试可视化
简单关卡逻辑
动画蓝图
UI
```

不要把复杂核心逻辑全部写在 Blueprint 里。

---

## 10. 每个任务的标准输出

每次完成一个功能，必须输出：

```text
1. 修改了哪些文件
2. 新增了哪些类
3. 核心逻辑是什么
4. 如何在 UE 中使用
5. 如何测试
6. 预期结果是什么
7. 可能风险是什么
8. 是否影响其他模块
```

如果不能运行测试，需要说明原因。

---

## 11. 测试要求

每个系统必须有测试地图或测试场景。

推荐测试地图：

```text
Test_Vehicles
Test_Roads
Test_Traffic
Test_Pedestrians
Prototype_500m
Demo_1km
```

### 车辆测试

必须验证：

```text
玩家能上车
玩家能下车
车辆能前进、后退、转向、刹车
车辆不会频繁翻车
下车位置不会卡进墙或车身
```

### 道路测试

必须验证：

```text
Spline 能生成道路
道路宽度正确
人行道生成正确
路灯/树木点位生成正确
路口可以手工调整
生成结果可以保存
```

### 交通测试

必须验证：

```text
AI 车能沿路线行驶
AI 车遇红灯停车
AI 车遇绿灯通行
AI 车不会大量堆积
车辆远离玩家后能回收
```

### 行人测试

必须验证：

```text
行人能沿路径行走
行人能在人行道生成
行人不会频繁穿墙
行人能在商业街形成基础人流
```

---

## 12. 性能目标

第一阶段目标平台：

```text
PC
1080p
中端显卡
45-60 FPS
```

性能预算：

```text
玩家附近 AI 车辆：20-40 辆
玩家附近行人：50-100 人
普通建筑尽量实例化
远景建筑使用低模或 HLOD
远处交通和行人低频更新
```

不要为了画质牺牲可运行性。

优先保证：

```text
地图能跑
驾驶稳定
加载稳定
帧率稳定
```

---

## 13. 里程碑

### v0.1 能走

```text
UE 项目创建
玩家角色可移动
基础镜头
测试地图
```

### v0.2 能开

```text
一辆可驾驶汽车
上下车
车辆镜头
基础车辆物理
```

### v0.3 有街

```text
道路生成器原型
人行道生成器原型
建筑体块生成器原型
500m 样板区
```

### v0.4 有车流

```text
AI 车辆
红绿灯
简单路口
车辆生成和回收
```

### v0.5 有人

```text
行人路径
行人生成
商业街行人
江边行人
```

### v0.6 有氛围

```text
昼夜
雨天
夜景
路灯
店招
环境音
```

### v1.0 MVP

```text
1km² 城市区域
自由步行
自由驾驶
基础车流
基础行人
天气昼夜
小地图
可打包展示
```

---

## 14. 优先开发任务

请按以下优先级工作：

```text
1. 项目目录和基础模块
2. 玩家角色基础移动
3. VehicleEnterExitComponent
4. 一辆可驾驶汽车
5. RoadSplineGenerator
6. SidewalkGenerator
7. BuildingBlockGenerator
8. StreetPropSpawner
9. TrafficLane
10. TrafficVehicleAI
11. TrafficLightController
12. PedestrianPath
13. PedestrianSpawner
14. TimeOfDayManager
15. WeatherManager
16. MinimapPrototype
17. AssetNamingValidator
18. PerformanceStatsPanel
```

不要跳到任务系统、剧情系统、警察系统。

---

## 15. Cursor / Codex 工作方式

### 好的任务方式

每次只处理一个明确任务，例如：

```text
实现 VehicleEnterExitComponent
实现 RoadSplineGenerator
实现 TrafficLightController
实现 PedestrianSpawner
```

### 不好的任务方式

不要这样工作：

```text
帮我做完整开放世界
帮我做一个 GTA
帮我生成整个城市
帮我一次性实现交通、行人、车辆、天气
```

### 每次开始任务前

先阅读：

```text
AGENTS.md
Docs/TechDesign.md
Docs/CityStyleBible.md
Docs/AssetNaming.md
```

然后给出：

```text
任务理解
实现计划
涉及文件
风险点
测试方式
```

得到确认后再修改代码。

---

## 16. 标准 Prompt 模板

使用 Cursor 或 Codex 时，可以按这个模板发任务：

```text
你是 UE5 C++ 高级开发 Agent。

项目名：《我在江城逛逛》。

请先阅读 AGENTS.md，遵守项目规则。

项目目标：
做一个江城风格开放世界驾驶漫游 Demo。
不做任务、不做警察、不做剧情、不做战斗。
核心是城市、车辆、行人、交通、天气和漫游体验。

当前任务：
实现【系统名称】。

功能要求：
1. ...
2. ...
3. ...

技术要求：
- 核心逻辑使用 C++
- 参数暴露给 Blueprint
- 配置数据优先使用 DataAsset 或 DataTable
- 不引入大型第三方依赖
- 不修改无关模块
- 不实现任务、警察、剧情、战斗相关内容

输出要求：
1. 修改文件列表
2. 类结构
3. 核心实现说明
4. UE 中的使用方法
5. 测试地图建议
6. 测试步骤
7. 可能风险
```

---

## 17. RoadSplineGenerator 首个任务说明

如果当前还没有开发任务，建议第一个工具任务做 RoadSplineGenerator。

任务目标：

```text
实现一个 UE5 道路 Spline 生成器原型。
设计师可以在关卡中画一条 Spline，工具自动生成道路、人行道、路灯点位和树木点位。
```

功能要求：

```text
1. 支持双车道道路。
2. 支持四车道道路。
3. 支持江边路类型。
4. 支持道路宽度参数。
5. 支持人行道宽度参数。
6. 支持每隔固定距离生成路灯点位。
7. 支持每隔固定距离生成树木点位。
8. 生成结果可以在编辑器中预览。
9. 参数需要暴露在 Details 面板。
10. 不需要一开始处理复杂路口。
```

建议类：

```text
ARoadSplineActor
URoadSplineComponent
URoadGenerationComponent
URoadTypeDataAsset
FStreetPropSpawnRule
```

测试方式：

```text
1. 打开 Test_Roads 地图。
2. 放置 BP_RoadSplineActor。
3. 拉出一条 100 米左右的曲线路径。
4. 设置道路类型为双车道。
5. 点击生成或触发 Construction Script。
6. 检查道路、人行道、路灯点位、树木点位是否正确。
7. 切换为四车道，检查宽度变化。
8. 保存关卡，重新打开，确认生成结果仍然存在。
```

---

## 18. VehicleEnterExitComponent 首个玩法任务说明

另一个优先任务是 VehicleEnterExitComponent。

任务目标：

```text
玩家靠近可驾驶车辆时显示提示，按键上车，切换到车辆控制，按键下车，回到角色控制。
```

功能要求：

```text
1. 玩家靠近车辆时检测交互范围。
2. 屏幕显示“按 E 上车”。
3. 按 E 后玩家进入车辆。
4. 切换输入控制到车辆。
5. 玩家角色隐藏或附着到驾驶位。
6. 车辆开始接受驾驶输入。
7. 按 F 下车。
8. 下车时检测车辆左右两侧安全位置。
9. 如果下车位置被阻挡，尝试另一个位置。
10. 下车后恢复玩家角色控制。
```

建议类：

```text
UVehicleEnterExitComponent
ADriveableVehicleBase
UVehicleSeatComponent
APlayerCharacter
```

测试方式：

```text
1. 打开 Test_Vehicles 地图。
2. 放置玩家角色和一辆 BP_DriveableCar_Sedan。
3. 玩家靠近车辆。
4. 检查是否出现交互提示。
5. 按 E 上车。
6. 检查控制权是否切换到车辆。
7. 驾驶车辆前进、转向、刹车。
8. 按 F 下车。
9. 检查角色是否出现在安全位置。
10. 重复多次上下车，确认没有卡死。
```

---

## 19. 项目成功标准

第一个成功版本不是内容有多大，而是玩家进入游戏后能自然产生这种感觉：

```text
我好像真的在一座有江城味的城市里闲逛。
我可以走路，可以开车，可以看江，可以过桥，可以穿街。
即使没有任务，也愿意在里面逛一会儿。
```

v1.0 MVP 验收标准：

```text
玩家能连续游玩 15 分钟。
玩家能自由步行和驾驶。
地图有至少 3 个记忆点。
城市有基础车流和行人。
白天、黄昏、雨夜差异明显。
开车体验稳定。
地图可以继续扩展。
道路和建筑工具链可继续生产内容。
```

---

## 20. 最重要的原则

不要把项目做散。

永远优先做：

```text
城市
道路
车辆
行人
车流
天气
氛围
性能
```

不要提前做：

```text
剧情
任务
警察
战斗
复杂系统
```

本项目的第一目标是：

```text
让玩家能在江城里舒服地逛。
```
