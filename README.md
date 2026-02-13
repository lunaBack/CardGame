# 纸牌游戏程序说明文档

## 1. 项目概述

本项目是一个基于Cocos2d-x引擎开发的纸牌游戏，采用MVC架构设计模式，实现了一个具有基本游戏功能的纸牌游戏。游戏支持关卡配置、纸牌移动、动画效果、撤销操作和胜利检测等核心功能。

### 1.1 技术栈

- **开发语言**：C++
- **游戏引擎**：Cocos2d-x
- **配置文件**：JSON
- **项目结构**：MVC架构

## 2. 项目结构

项目采用标准的MVC架构，将代码分为模型（Model）、视图（View）和控制器（Controller）三个主要部分。同时，为了更好地组织代码，还添加了管理器（Manager）、配置（Config）和服务（Service）等辅助模块。

```
Classes/
├── configs/              # 配置文件相关
│   ├── loaders/          # 配置加载器
│   │   ├── LevelConfigLoader.cpp
│   │   └── LevelConfigLoader.h
│   └── models/           # 配置模型
│       ├── CardResConfig.h
│       ├── LevelConfig.h
│       └── level_1.json
├── controllers/          # 控制器
│   ├── GameController.cpp
│   └── GameController.h
├── managers/             # 管理器
│   ├── GameManager.cpp
│   └── GameManager.h
├── models/               # 数据模型
│   ├── CardModel.cpp
│   ├── CardModel.h
│   ├── GameModel.cpp
│   └── GameModel.h
├── services/             # 服务
│   └── GameModelFromLevelGenerator.h
├── views/                # 视图
│   ├── res/              # 资源文件
│   ├── CardView.cpp
│   ├── CardView.h
│   ├── GameScene.cpp
│   └── GameScene.h
├── AppDelegate.cpp       # 应用程序入口
└── AppDelegate.h         # 应用程序入口头文件
```

### 2.1 核心模块说明

| 模块 | 主要职责 | 文件位置 | <mcfile>引用 |
|------|---------|----------|------------|
| 应用入口 | 初始化游戏引擎和场景 | AppDelegate.cpp | <mcfile name="AppDelegate.cpp" path="d:\\SolitaireGame\\Classes\\AppDelegate.cpp"></mcfile> |
| 游戏控制器 | 处理游戏逻辑和用户交互 | controllers/GameController.cpp | <mcfile name="GameController.cpp" path="d:\\SolitaireGame\\Classes\\controllers\\GameController.cpp"></mcfile> |
| 游戏场景 | 管理游戏界面和渲染 | views/GameScene.cpp | <mcfile name="GameScene.cpp" path="d:\\SolitaireGame\\Classes\\views\\GameScene.cpp"></mcfile> |
| 游戏模型 | 存储游戏数据和状态 | models/GameModel.cpp | <mcfile name="GameModel.cpp" path="d:\\SolitaireGame\\Classes\\models\\GameModel.cpp"></mcfile> |
| 纸牌模型 | 存储纸牌数据和状态 | models/CardModel.cpp | <mcfile name="CardModel.cpp" path="d:\\SolitaireGame\\Classes\\models\\CardModel.cpp"></mcfile> |
| 游戏管理器 | 管理游戏模型和操作 | managers/GameManager.cpp | <mcfile name="GameManager.cpp" path="d:\\SolitaireGame\\Classes\\managers\\GameManager.cpp"></mcfile> |
| 关卡配置加载器 | 加载和解析关卡配置 | configs/loaders/LevelConfigLoader.cpp | <mcfile name="LevelConfigLoader.cpp" path="d:\\SolitaireGame\\Classes\\configs\\loaders\\LevelConfigLoader.cpp"></mcfile> |

## 3. 系统架构与主流程

### 3.1 架构设计

本项目采用经典的MVC（模型-视图-控制器）架构，同时引入了管理器（Manager）和服务（Service）等辅助组件，形成了一个清晰、模块化的系统结构。

```mermaid
flowchart TD
    subgraph 视图层
        GameScene[GameScene 游戏场景]
        CardView[CardView 纸牌视图]
    end

    subgraph 控制器层
        GameController[GameController 游戏控制器]
    end

    subgraph 模型层
        GameModel[GameModel 游戏模型]
        CardModel[CardModel 纸牌模型]
        GameManager[GameManager 游戏管理器]
    end

    subgraph 配置与服务
        LevelConfig[LevelConfig 关卡配置]
        LevelConfigLoader[LevelConfigLoader 配置加载器]
        GameGeneratorService[GameGeneratorService 游戏生成服务]
    end

    AppDelegate[AppDelegate 应用入口] -->|初始化| GameController
    GameController -->|加载配置| LevelConfigLoader
    LevelConfigLoader -->|解析| LevelConfig
    GameController -->|生成游戏模型| GameGeneratorService
    GameGeneratorService -->|创建| GameModel
    GameModel -->|包含| CardModel
    GameController -->|设置游戏模型| GameManager
    GameController -->|初始化游戏视图| GameScene
    GameScene -->|创建| CardView
    GameScene -->|用户交互| GameController
    GameController -->|更新游戏状态| GameManager
    GameManager -->|更新| GameModel
    GameController -->|检查胜利| GameScene
```

### 3.2 主流程

1. **应用启动**：`AppDelegate::applicationDidFinishLaunching()` 方法被调用，初始化游戏引擎和窗口设置。
2. **场景创建**：创建 `GameScene` 实例并设置为当前场景。
3. **游戏初始化**：`GameController::startGame()` 方法被调用，加载关卡配置并生成游戏模型。
4. **游戏运行**：
   - 用户点击储备区或游戏区的纸牌
   - `GameController` 处理点击事件，判断是否可以移动纸牌
   - 如果可以移动，更新游戏模型并执行动画效果
   - 检查游戏是否胜利
5. **游戏胜利**：当所有游戏区纸牌都被移走时，显示胜利界面。

## 4. 核心功能模块

### 4.1 游戏初始化与配置加载

**功能说明**：负责加载关卡配置文件并生成游戏模型。

**实现细节**：
- 通过 `LevelConfigLoader::loadFromJson()` 方法从JSON文件加载关卡配置
- 使用 `GameGeneratorService::generateGameModel()` 方法根据配置生成游戏模型
- 配置文件包含纸牌的初始位置、状态等信息

**配置文件格式**：
```json
{
  "cards": [
    {
      "id": 1,
      "face": 1,
      "suit": 1,
      "isFaceUp": true,
      "x": 100,
      "y": 100,
      "area": "playfield"
    }
  ]
}
```

### 4.2 纸牌移动与动画

**功能说明**：处理纸牌的移动逻辑和动画效果。

**实现细节**：
- 支持从储备区移动纸牌到堆叠区
- 支持从游戏区移动纸牌到堆叠区（当面值相差1时）
- 使用Cocos2d-x的动作系统实现平滑的移动动画
- 在移动过程中设置 `_isAnimating` 标志，防止用户在动画过程中进行新的操作

**关键方法**：
- `GameController::moveReserveToStack()`
- `GameController::movePlayfieldToStack()`
- `GameController::undoLastMove()`

### 4.3 游戏胜利检测

**功能说明**：检测游戏是否胜利。

**实现细节**：
- 当所有游戏区纸牌都被移走时，游戏胜利
- 胜利时显示 "WIN" 文字，并禁用所有触摸事件

**关键方法**：
- `GameController::checkVictory()`
- `GameScene::showVictoryUI()`

### 4.4 撤销操作

**功能说明**：允许用户撤销上一步操作。

**实现细节**：
- 将堆叠区顶部的纸牌移回储备区
- 更新游戏模型和视图
- 执行移动动画效果

**关键方法**：
- `GameController::undoLastMove()`
- `GameManager::moveStackToReserve()`

### 4.5 触摸事件处理

**功能说明**：处理用户的触摸输入。

**实现细节**：
- 使用Cocos2d-x的事件分发系统处理触摸事件
- 实现了遮挡检测，确保只有最上层的纸牌可以被点击
- 根据点击位置判断是点击了储备区还是游戏区的纸牌

**关键方法**：
- `GameScene::setupTouchListener()`
- `GameController::handleReserveCardClick()`
- `GameController::handlePlayfieldCardClick()`

## 5. 游戏规则

### 5.1 基本规则

1. **游戏目标**：将所有游戏区的纸牌移到堆叠区。

2. **移动规则**：
   - 储备区的纸牌只能移动到堆叠区的顶部
   - 游戏区的纸牌只有当它的面值与堆叠区顶部纸牌的面值相差1时，才能移动到堆叠区
   - 每次只能移动一张纸牌

3. **撤销操作**：
   - 可以通过点击 "UNDO" 按钮撤销上一步操作
   - 撤销操作会将堆叠区顶部的纸牌移回储备区

### 5.2 胜利条件

当游戏区的所有纸牌都被移到堆叠区时，游戏胜利。

## 6. 代码优化建议

### 6.1 代码结构优化

1. **资源路径管理**：
   - 当前代码中硬编码了许多资源路径，建议使用相对路径或配置文件管理
   - 例如：`BACKGROUND_IMAGE_PATH` 和 `configFilePath` 等路径应统一管理

2. **错误处理**：
   - 增加更详细的错误处理和日志记录
   - 对于资源加载失败等情况，提供更友好的错误提示

3. **内存管理**：
   - 确保所有动态分配的内存都能正确释放
   - 特别是在游戏重启或场景切换时


### 6.2 可能的功能扩展

1. **关卡系统**：
   - 实现更完善的关卡系统，支持多个关卡和难度设置
   - 增加关卡选择界面

2. **计分系统**：
   - 实现计分系统，根据移动次数和时间计算得分
   - 保存最高分记录

3. **音效系统**：
   - 添加游戏音效和背景音乐
   - 提供音效开关选项

4. **多语言支持**：
   - 实现多语言支持，适应不同地区的用户

## 7. 开发环境与构建

### 7.1 开发环境

- **操作系统**：Windows 11
- **开发工具**：Visual Studio 2026
- **游戏引擎**：Cocos2d-x

### 7.2 构建步骤

1. **环境搭建**：安装Cocos2d-x引擎和Visual Studio
2. **项目配置**：配置项目的包含目录和库目录
3. **编译构建**：在Visual Studio中编译项目
4. **运行游戏**：构建成功后运行游戏

## 8. 运行说明

### 8.1 启动游戏

1. 构建项目后，运行生成的可执行文件
2. 游戏会自动加载第一个关卡（level_1.json）

### 8.2 游戏操作

- **点击储备区纸牌**：将顶部纸牌移到堆叠区
- **点击游戏区纸牌**：当面值与堆叠区顶部纸牌相差1时，移动到堆叠区
- **点击 "UNDO" 按钮**：撤销上一步操作

### 8.3 关卡配置

- 关卡配置文件位于 `configs/models/` 目录下
- 命名格式为 `level_*.json`，其中 `*` 是关卡编号
- 可以通过修改配置文件或创建新的配置文件来添加新关卡

## 9. 故障排除

### 9.1 常见问题

1. **游戏无法启动**：
   - 检查资源文件路径是否正确
   - 确保Cocos2d-x引擎正确安装

2. **纸牌无法移动**：
   - 检查点击的纸牌是否被其他纸牌遮挡
   - 确保点击的纸牌与堆叠区顶部纸牌面值相差1

3. **动画效果不流畅**：
   - 检查设备性能是否足够
   - 考虑降低动画复杂度

### 9.2 日志系统

游戏使用Cocos2d-x的日志系统记录运行状态和错误信息，可通过控制台查看日志输出，帮助诊断问题。

## 10. 总结与展望

本项目实现了一个基本的纸牌游戏，包含了游戏初始化、纸牌移动、动画效果、撤销操作和胜利检测等核心功能。通过MVC架构设计，代码结构清晰，易于维护和扩展。

未来可以考虑以下方向的扩展：

1. **增加游戏模式**：实现更多种类的纸牌游戏规则
2. **提升视觉效果**：改进纸牌和界面的视觉效果
3. **添加社交功能**：支持在线排行榜和成就系统
4. **跨平台支持**：将游戏移植到更多平台
