/**
 * GameController.h
 * 
 * 游戏控制器头文件
 * 
 * 此类是游戏的核心控制器，负责协调 Model（数据模型）和 View（视图）之间的交互。
 * 作为 MVC 架构中的 Controller 层，它的主要职责包括：
 * 
 * 核心功能：
 * - 初始化和管理游戏关卡
 * - 处理用户输入事件（卡牌点击、撤销操作）
 * - 协调数据模型的更新和视图的渲染
 * - 执行游戏规则验证（遮挡检测、点数匹配）
 * - 管理动画播放和状态同步
 * - 检查并处理游戏胜利条件
 * 
 * 设计模式：
 * - 单例模式：确保全局只有一个游戏控制器实例
 * - MVC 模式：作为 Controller 协调 Model 和 View
 * 
 * 工作流程：
 * 1. startGame() 加载关卡配置并初始化游戏
 * 2. 处理用户点击事件（handleReserveCardClick / handlePlayfieldCardClick）
 * 3. 验证游戏规则（遮挡检测、点数匹配）
 * 4. 更新数据模型（通过 GameManager）
 * 5. 执行视图动画（通过 GameScene）
 * 6. 检查胜利条件
 * 
 * @note 所有涉及视图的操作都通过动画锁机制确保同步
 */

#pragma once

// ========== 项目配置和加载器 ==========
#include "configs/loaders/LevelConfigLoader.h"  // 关卡配置加载器

// ========== 管理器层 ==========
#include "managers/GameManager.h"               // 游戏数据管理器

// ========== 视图层 ==========
#include "views/CardView.h"                     // 卡牌视图

// ========== 模型层 ==========
#include "models/CardModel.h"                   // 卡牌数据模型

// ========== 前向声明 ==========
// 避免头文件循环依赖，只声明类型，不包含完整定义
class GameScene;      // 游戏场景类
class LevelConfig;    // 关卡配置类

/**
 * 游戏控制器类
 * 
 * 作为 MVC 架构的 Controller 层，协调游戏逻辑、数据模型和用户界面。
 * 
 * 主要职责：
 * 1. 关卡管理：加载关卡配置，初始化游戏场景
 * 2. 事件处理：响应用户的卡牌点击和撤销操作
 * 3. 规则验证：检查卡牌是否可以移动（遮挡检测、点数匹配）
 * 4. 状态同步：协调数据更新和视图动画
 * 5. 胜利检测：监测游戏是否达成胜利条件
 * 
 * 单例模式：
 * - 使用静态方法 getInstance() 获取唯一实例
 * - 构造函数为私有，防止外部直接创建实例
 * 
 * 动画锁机制：
 * - 使用 _isAnimating 标志防止动画播放期间的操作
 * - 确保数据状态和视图状态的一致性
 * 
 * 典型使用流程：
 * @code
 *   // 1. 获取控制器实例
 *   auto controller = GameController::getInstance();
 *   
 *   // 2. 启动游戏
 *   controller->startGame(gameScene, 1);  // 启动第1关
 *   
 *   // 3. 用户交互由场景触发回调
 *   // handleReserveCardClick() / handlePlayfieldCardClick()
 *   
 *   // 4. 撤销操作
 *   controller->undoLastMove();
 * @endcode
 */
class GameController
{
public:
    /**
     * 获取游戏控制器的单例实例
     * 
     * 使用静态局部变量实现线程安全的懒汉单例模式。
     * 
     * @return 游戏控制器的全局唯一实例指针
     * 
     * @note C++11 及以后版本保证静态局部变量的线程安全初始化
     */
    static GameController* getInstance();

    // ========== 游戏生命周期管理 ==========

    /**
     * 启动指定关卡的游戏
     * 
     * 完成游戏的完整初始化流程：
     * 1. 加载关卡配置文件（JSON 格式）
     * 2. 生成游戏数据模型（通过 GameGeneratorService）
     * 3. 设置游戏管理器的数据模型
     * 4. 初始化游戏场景视图
     * 5. 绑定用户交互回调函数
     * 
     * @param scene 游戏场景指针，用于显示游戏界面和处理用户交互
     * @param levelId 要加载的关卡编号（从 1 开始）
     * 
     * @note 此方法是游戏的入口点，应在应用启动后调用
     * @note 如果关卡配置加载失败，会输出错误日志并提前返回
     * 
     * @see GameGeneratorService::generateGameModel
     * @see GameScene::initGameView
     */
    void startGame(GameScene* scene, int levelId);

    // ========== 备用牌区操作 ==========

    /**
     * 处理备用牌区卡牌的点击事件
     * 
     * 当用户点击备用牌区的卡牌时触发。执行以下验证和操作：
     * 1. 检查动画锁状态（动画播放中则忽略）
     * 2. 验证点击的是否为最上层卡牌（只有最上层可点击）
     * 3. 调用 moveReserveToStack() 执行实际的移动操作
     * 
     * @param cardId 被点击的卡牌的唯一标识符
     * 
     * @note 只有备用牌区最上层（vector 末尾）的卡牌可以被点击
     * @note 如果不满足条件，操作会被忽略并输出日志
     * 
     * @see moveReserveToStack
     */
    void handleReserveCardClick(int cardId);

    /**
     * 执行备用牌区到手牌堆的卡牌移动
     * 
     * 协调数据模型更新和视图动画的完整流程：
     * 1. 更新数据模型（从备用牌区移除，添加到手牌堆）
     * 2. 将卡牌精灵移到场景根节点（便于跨区域动画）
     * 3. 重新排列备用牌区剩余卡牌的位置
     * 4. 执行移动动画到手牌堆位置
     * 5. 动画完成后将卡牌精灵放入手牌堆容器
     * 
     * @param cardId 要移动的卡牌的唯一标识符
     * 
     * @note 使用动画锁机制防止动画期间的其他操作
     * @note 移动过程分为数据层和视图层两部分，确保状态一致
     */
    void moveReserveToStack(int cardId);

    // ========== 主牌区操作 ==========

    /**
     * 处理主牌区卡牌的点击事件
     * 
     * 当用户点击主牌区的卡牌时触发。执行完整的游戏规则验证：
     * 1. 检查动画锁状态（动画播放中则忽略）
     * 2. 遮挡检测：检查卡牌是否被其他卡牌遮挡
     * 3. 点数匹配：验证卡牌点数是否与手牌堆顶部相差 1
     * 4. 满足条件后调用 movePlayfieldToStack() 执行移动
     * 
     * 游戏规则：
     * - 只能点击未被遮挡的卡牌
     * - 卡牌点数必须与手牌堆顶部卡牌相差 1（允许 +1 或 -1）
     * 
     * @param cardId 被点击的卡牌的唯一标识符
     * 
     * @note 遮挡检测通过包围盒相交判断实现
     * @note 点数匹配使用绝对值差值判断
     * 
     * @see movePlayfieldToStack
     */
    void handlePlayfieldCardClick(int cardId);

    /**
     * 执行主牌区到手牌堆的卡牌移动
     * 
     * 协调数据模型更新和视图动画的完整流程：
     * 1. 更新数据模型（从主牌区移除，添加到手牌堆）
     * 2. 将卡牌精灵移到场景根节点（便于跨区域动画）
     * 3. 执行移动动画到手牌堆位置
     * 4. 动画完成后将卡牌精灵放入手牌堆容器
     * 5. 检查是否达成胜利条件（主牌区清空）
     * 
     * @param cardId 要移动的卡牌的唯一标识符
     * 
     * @note 使用动画锁机制防止动画期间的其他操作
     * @note 每次成功移动后都会检查胜利条件
     * 
     * @see checkVictory
     */
    void movePlayfieldToStack(int cardId);

    // ========== 撤销操作 ==========

    /**
     * 撤销上一步操作
     * 
     * 将手牌堆顶部的卡牌移回备用牌区，恢复游戏状态到上一步。
     * 
     * 执行流程：
     * 1. 检查动画锁状态（动画播放中则阻止）
     * 2. 执行数据模型的撤销（通过 GameManager）
     * 3. 将卡牌精灵移到场景根节点
     * 4. 执行移动动画到备用牌区位置
     * 5. 动画完成后重新排列备用牌区的卡牌
     * 
     * 游戏规则限制：
     * - 必须保留手牌堆中的最后一张底牌（至少保持 1 张）
     * - 如果手牌堆为空或只剩底牌，撤销操作将失败
     * 
     * @note 使用动画锁机制防止撤销期间的其他操作
     * @note 撤销失败时会输出相应的日志信息
     * 
     * @warning 不能撤销到手牌堆为空的状态
     */
    void undoLastMove();

    // ========== 游戏状态检测 ==========

    /**
     * 检查游戏胜利条件
     * 
     * 检测游戏是否达成胜利条件，即主牌区的所有卡牌是否已被清空。
     * 如果达成胜利条件，显示胜利界面并输出庆祝日志。
     * 
     * 胜利条件：
     * - 主牌区（playfieldCards）的卡牌数量为 0
     * 
     * 触发时机：
     * - 每次从主牌区移动卡牌到手牌堆后自动调用
     * 
     * @note 胜利后会显示 "WIN" 界面并移除所有交互监听
     * @note 此方法在每次 movePlayfieldToStack() 完成后调用
     * 
     * @see GameScene::showVictoryUI
     */
    void checkVictory();

private:
    /**
     * 私有构造函数
     * 
     * 实现单例模式，防止外部直接创建实例。
     * 初始化游戏管理器。
     */
    GameController();

    // ========== 关卡配置数据 ==========

    /**
     * 当前关卡的配置数据
     * 
     * 存储从 JSON 文件加载的关卡配置信息，包括：
     * - 主牌区的卡牌布局和位置
     * - 备用牌区的初始卡牌
     * - 手牌堆的初始卡牌
     * 
     * @note 在 startGame() 中加载，生成 GameModel 后不再使用
     */
    LevelConfig* _config = nullptr;

    // ========== 核心组件引用 ==========

    /**
     * 游戏数据管理器
     * 
     * 负责管理游戏的核心数据模型（GameModel）和业务逻辑。
     * 提供卡牌在不同区域间移动的数据层操作。
     * 
     * @note 由控制器创建并持有，负责其内存管理
     */
    GameManager* _gameManager = nullptr;

    /**
     * 游戏场景视图
     * 
     * 负责游戏的视图渲染和用户交互。
     * 控制器通过此引用：
     * - 查找卡牌精灵
     * - 触发视图动画
     * - 更新界面布局
     * - 显示胜利界面
     * 
     * @note 由外部传入（在 startGame() 中设置），不负责其内存管理
     */
    GameScene* _gameScene = nullptr;

    // ========== 状态控制标志 ==========

    /**
     * 动画播放锁
     * 
     * 用于控制游戏操作的同步，防止动画播放期间的状态混乱。
     * 
     * 工作机制：
     * - true: 有动画正在播放，阻止所有用户操作
     * - false: 没有动画播放，允许用户操作
     * 
     * 使用场景：
     * - moveReserveToStack(): 卡牌移动动画期间加锁
     * - movePlayfieldToStack(): 卡牌收集动画期间加锁
     * - undoLastMove(): 撤销动画期间加锁
     * 
     * @note 动画完成后的回调函数中会自动解锁
     * @note 所有用户操作入口都应检查此标志
     */
    bool _isAnimating = false;
};