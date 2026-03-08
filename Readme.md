# Unreal Engine 5 Roguelite 动作射击项目技术总结

### 此处仅为C++代码部分`cpp1\Source\...`

## 项目概览
本项目是一个从零开始构建的俯视角 Roguelite 动作射击游戏原型。项目完全采用 **UE5 C++** 开发核心框架（除敌人具体 AI 行为逻辑采用蓝图外），实现了包括战斗系统、局内外双循环经济系统、跨关卡数据持久化以及数据驱动的装备系统在内的完整游戏循环。

## 核心技术架构

### 1. 跨关卡状态与持久化系统 (Persistence & State Management)
*   **双层持久化设计**：利用 `ULFGameInstance` 作为内存中枢，管理跨关卡（战斗关至商店关）的临时状态（如当前血量、已购装备），并通过 `ULFSaveGame` 实现局外永久进度（Meta-Progression）的磁盘序列化。
*   **Run-Based 循环逻辑**：设计了完整的 Run 生命周期管理。在 `StartNewRun` 时根据永久属性（Permanent Stats）初始化玩家基础值，在 `EndCurrentRun` 时进行结算并转换货币奖励。
*   **关卡切换数据存取**：实现了 `SavePlayerStateToInstance` 和 `LoadPlayerStateFromInstance` 机制，确保玩家在不同关卡间平滑过渡，状态不丢失。

### 2. 组件化战斗与属性系统 (Component-Based Combat)
*   **模块化属性组件**：开发了独立的 `HealthComponent`、`ArmorComponent` 和 `PlayerStatsComponent`。采用**装饰者模式**思想，伤害首先由护甲组件处理（减伤逻辑），剩余部分再传递给生命组件。
*   **委托驱动的 UI 更新**：所有组件均暴露 `DYNAMIC_MULTICAST_DELEGATE`。HUD 系统通过订阅这些委托实现数据驱动的 UI 刷新，彻底解耦了逻辑层与表现层。
*   **全局伤害监听**：在 `ALFGameStateBase` 中定义了全局静态委托，任何 Actor 的受伤动作都会触发。此机制支撑了全局浮动战斗文字（Floating Combat Text）的实现，无需每个 Actor 单独处理。

### 3. 数据驱动的装备与物品系统 (Data-Driven Design)
*   **Data Assets 架构**：通过继承 `UDataAsset` 定义了 `LFItemDefinition` 和 `LFEquipableWeaponDefinition`。武器的数值、模型、动画蓝图、输入映射（Enhanced Input Context）均在编辑器中配置。
*   **动态武器装配**：实现了基于 Socket 的动态武器挂载系统，支持在运行时根据 Data Asset 自动切换角色动画实例和输入处理逻辑。
*   **灵活的拾取物系统**：利用数据表（DataTable）驱动拾取物属性，支持局内货币、消耗品和武器的统一处理。

### 4. 交互与 UI 架构 (Interaction & UI)
*   **接口驱动交互**：定义了 `IInteractableInterface`，支持传送门、商人、拾取物等多种交互目标。玩家角色采用重叠感知（Overlap）加距离权重排序算法，实时锁定“最佳交互对象”。
*   **分层 UI 管理**：由 `ALFHUD` 统一管理模态窗口（商店、暂停菜单、结算页）。通过状态机模式处理不同场景下的输入模式切换（Game vs UI Mode）。
*   **浮动战斗文字系统**：结合屏幕坐标映射（ProjectWorldToScreen）与 DPI 缩放补偿，实现了高性能的损伤数值弹出特效。

### 5. 动态环境威胁系统 (Lava Level Mechanics)
*   **基于导航网格的随机生成**：开发了 `ALavaBallManager`，利用 `UNavigationSystemV1` 实时在玩家附近的合法导航区域（Navigable Radius）内寻找随机坐标。
*   **物理破碎与残骸回收**：集成 **UE5 Chaos 物理系统**。熔岩球（Lava Ball）在撞击瞬间切换为几何体集合（Geometry Collection）并施加径向冲量（Radial Impulse）。设计了自定义的“平滑下沉”算法，通过 Tick 动态控制 Actor 位移实现残骸的自然回收。
*   **多 Actor 联动预警**：实现了管理器、预警贴花（Decal）与物理实体之间的生命周期解耦，确保预警效果在实体落地时精准销毁。

### 6. C++ 与蓝图协同 (C++ & Blueprint Hybrid)
*   **AI 基础框架**：在 C++ 中构建了 `ABaseEnmey` 基类，集成了感知组件（Perception）和战斗逻辑，通过 `OnEnemyPerceivePlayer` 委托为蓝图侧的行为树（Behavior Tree）提供精确的感知输入。
*   **性能优化**：将高性能要求的射线检测（鼠标追踪旋转）、状态存储、数值计算保留在 C++，将视觉表现、特效触发和 AI 决策流交给蓝图，实现了开发效率与运行性能的平衡。

## 技术挑战与解决方案
*   **解决武器挂载导致的动画同步问题**：通过软引用加载（Soft Object Pointer）与异步加载检查，确保了武器切换时动画蓝图的无缝替换，避免了资源加载导致的卡顿或崩溃。
*   **跨关卡 UI 引用丢失修复**：通过重构 `ALFHUD` 的初始化流程，引入 `OnPossessedPawnChanged` 监听，解决了角色重生或过场后 UI 委托解绑的顽疾。
*   **优化大规模伤害数值显示**：利用 `UCanvasPanelSlot` 管理浮动文字池，减少了 Widget 的频繁创建销毁开销。
