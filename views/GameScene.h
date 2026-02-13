/**
 * GameScene.h
 * 
 * 游戏场景头文件
 * 
 * 此类是游戏的主场景，负责整个游戏界面的渲染和用户交互。
 * 作为 MVC 架构中的 View 层，它的主要职责包括：
 * 
 * 核心功能：
 * - 创建和管理游戏场景
 * - 初始化三个游戏区域（主牌区、备用牌区、手牌堆）
 * - 根据游戏数据模型渲染所有卡牌视图
 * - 处理用户的触摸交互（点击卡牌）
 * - 管理UI元素（回退按钮、胜利界面）
 * - 提供卡牌视图的查找和动画支持
 * 
 * 游戏区域布局：
 * ┌─────────────────────────────────┐
 * │                                 │
 * │      主牌区 (PlayField)         │
 * │    [卡牌堆叠区域]               │
 * │                                 │
 * ├──────────────┬──────────────────┤
 * │              │                  │
 * │  备用牌区    │    手牌堆        │
 * │  (Reserve)   │    (Stack)      │
 * │              │    [UNDO]       │
 * └──────────────┴──────────────────┘
 * 
 * 交互回调：
 * - onReserveCardClick: 备用牌区卡牌点击
 * - onPlayfieldCardClick: 主牌区卡牌点击
 * - onUndoClick: 撤销按钮点击
 * 
 * @note 继承自 cocos2d::Scene，使用 Cocos2d-x 引擎渲染
 * @note 使用 CREATE_FUNC 宏简化对象创建
 */

#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

// ========== 项目内部头文件 ==========
#include "models/GameModel.h"  // 游戏数据模型

// ========== 框架头文件 ==========
#include "cocos2d.h"           // Cocos2d-x 核心框架

// ========== 标准库头文件 ==========
#include <functional>          // std::function（回调函数）

// ========== 前向声明 ==========
class CardView;  // 卡牌视图类（避免循环依赖）

/**
 * 游戏场景类
 * 
 * 游戏的主场景，负责所有游戏界面的渲染和用户交互。
 * 继承自 cocos2d::Scene，使用 Cocos2d-x 引擎进行渲染。
 * 
 * 主要职责：
 * 1. 场景管理：创建和初始化游戏场景
 * 2. 区域布局：管理三个游戏区域的创建和布局
 * 3. 视图渲染：根据数据模型创建和更新卡牌视图
 * 4. 用户交互：处理触摸事件和按钮点击
 * 5. 动画支持：为卡牌移动提供位置查询和布局更新
 * 6. UI显示：显示胜利界面和其他UI元素
 * 
 * 设计特点：
 * - 纯视图层，不包含游戏逻辑
 * - 通过回调函数与控制器通信
 * - 支持按ID查找卡牌视图
 * - 提供动画所需的位置信息
 * 
 * 典型使用流程：
 * @code
 *   // 1. 创建场景
 *   auto scene = GameScene::createScene();
 *   
 *   // 2. 设置回调函数（由控制器设置）
 *   gameScene->setOnReserveCardClick([](int id) { ... });
 *   gameScene->setOnPlayfieldCardClick([](int id) { ... });
 *   gameScene->setOnUndoClick([]() { ... });
 *   
 *   // 3. 初始化游戏视图
 *   gameScene->initGameView(gameModel);
 *   
 *   // 4. 运行场景
 *   Director::getInstance()->runWithScene(scene);
 * @endcode
 * 
 * @note 使用 CREATE_FUNC(GameScene) 宏提供标准的 create() 方法
 */
class GameScene : public cocos2d::Scene
{
public:
    /**
     * 创建游戏场景（静态工厂方法）
     * 
     * 创建并返回游戏场景的实例。
     * 这是 Cocos2d-x 推荐的场景创建方式。
     * 
     * @return 新创建的游戏场景指针
     * 
     * @note 返回的对象已加入 autorelease 池
     * @note 实际调用的是 GameScene::create()，由 CREATE_FUNC 宏生成
     */
    static cocos2d::Scene* createScene();

    /**
     * 初始化游戏场景
     * 
     * 设置场景的基本布局和交互监听器。
     * 
     * 初始化流程：
     * 1. 调用父类 Scene 的初始化方法
     * 2. 创建游戏区域布局（setupLayout）
     * 3. 设置触摸事件监听器（setupTouchListener）
     * 
     * @return 初始化成功返回 true，失败返回 false
     * 
     * @note 此方法由 CREATE_FUNC 宏自动调用
     */
    virtual bool init();

    /**
     * 创建函数宏
     * 
     * 自动生成标准的 create() 静态方法。
     * 等价于：static GameScene* create();
     */
    CREATE_FUNC(GameScene);

    // ========== 游戏视图初始化 ==========

    /**
     * 根据游戏数据模型初始化游戏视图
     * 
     * 清除所有区域的旧卡牌，并根据游戏模型数据重新创建和放置所有卡牌视图。
     * 
     * 初始化流程：
     * 1. 清除三个区域的所有现有子节点
     * 2. 遍历主牌区数据，创建并放置卡牌视图
     * 3. 遍历备用牌区数据，创建并居中排列卡牌视图
     * 4. 遍历手牌堆数据，创建并堆叠卡牌视图
     * 
     * @param gameModel 游戏数据模型指针，包含所有卡牌的状态和位置信息
     * 
     * @note 此方法通常在游戏开始或重新开始时调用
     * @note 如果 gameModel 为 nullptr，方法会提前返回
     * 
     * @see CardView::create
     */
    void initGameView(GameModel* gameModel);

    // ========== 卡牌视图查询 ==========

    /**
     * 根据卡牌ID查找对应的卡牌视图
     * 
     * 按照优先级顺序搜索所有区域，查找指定ID的卡牌视图。
     * 
     * 搜索顺序：
     * 1. 主牌区 (PlayField)
     * 2. 备用牌区 (Reserve)
     * 3. 手牌堆 (Stack)
     * 4. 场景根节点（用于查找动画中的卡牌）
     * 
     * @param cardId 要查找的卡牌的唯一标识符
     * @return 找到的卡牌视图指针，如果未找到则返回 nullptr
     * 
     * @note 此方法用于在动画和状态更新时定位特定卡牌
     * @note 动画中的卡牌可能临时挂在场景根节点下
     */
    CardView* getCardSpriteById(int cardId);

    // ========== 位置查询（动画支持）==========

    /**
     * 获取手牌堆中卡牌的目标位置
     * 
     * 返回手牌堆区域内卡牌应该放置的固定位置坐标。
     * 手牌堆中的所有卡牌都堆叠在这个位置上。
     * 
     * @return 手牌堆卡牌的位置坐标（相对于手牌堆区域的局部坐标）
     * 
     * @note 此方法用于卡牌移动动画，提供目标位置
     * @note 坐标是相对于 _stackArea 容器的局部坐标
     */
    cocos2d::Vec2 getStackCardPosition() const;

    // ========== 布局更新（动画支持）==========

    /**
     * 更新备用牌区的卡牌布局
     * 
     * 根据当前备用牌区的卡牌数量，重新计算并更新每张卡牌的位置。
     * 卡牌将以居中对齐的方式水平排列，执行平滑的移动动画。
     * 
     * 更新流程：
     * 1. 获取备用牌区的卡牌列表
     * 2. 计算每张卡牌的新位置（水平居中排列）
     * 3. 为每张卡牌创建移动动画
     * 4. 执行动画，平滑过渡到新位置
     * 
     * @param gameModel 游戏数据模型指针，包含备用牌区的卡牌列表
     * 
     * @note 此方法在卡牌移动或撤销后调用，保持布局整齐
     * @note 使用动画过渡，视觉效果更流畅
     * @note 如果 gameModel 为 nullptr，方法会提前返回
     */
    void updateReserveLayout(GameModel* gameModel);

    // ========== UI 显示 ==========

    /**
     * 显示游戏胜利界面
     * 
     * 当玩家赢得游戏时调用，显示 "WIN" 文字并禁用所有交互。
     * 
     * 显示流程：
     * 1. 移除场景的所有事件监听器（禁用交互）
     * 2. 创建胜利文字标签（大号字体）
     * 3. 将文字放置在屏幕正中央
     * 4. 使用高 ZOrder 确保文字显示在最上层
     * 
     * @note 调用后玩家将无法进行任何操作
     * @note 文字使用白色，字体大小为 96
     */
    void showVictoryUI();

    // ========== 回调函数设置 ==========
    // 由控制器设置回调函数，将用户交互事件传递给控制器处理

    /**
     * 设置备用牌区卡牌点击回调函数
     * 
     * 当用户点击备用牌区的卡牌时，会调用此回调函数。
     * 
     * @param callback 回调函数，参数为被点击卡牌的 ID
     * 
     * @note 回调函数由控制器提供，用于处理游戏逻辑
     */
    void setOnReserveCardClick(const std::function<void(int)>& callback) { 
        _onReserveCardClick = callback; 
    }

    /**
     * 设置主牌区卡牌点击回调函数
     * 
     * 当用户点击主牌区的卡牌时，会调用此回调函数。
     * 
     * @param callback 回调函数，参数为被点击卡牌的 ID
     * 
     * @note 回调函数由控制器提供，用于处理游戏逻辑
     */
    void setOnPlayfieldCardClick(const std::function<void(int)>& callback) { 
        _onPlayfieldCardClick = callback; 
    }

    /**
     * 设置撤销按钮点击回调函数
     * 
     * 当用户点击 UNDO 按钮时，会调用此回调函数。
     * 
     * @param callback 回调函数，无参数
     * 
     * @note 回调函数由控制器提供，用于处理撤销逻辑
     */
    void setOnUndoClick(const std::function<void()>& callback) { 
        _onUndoClick = callback; 
    }

private:
    // ========== 私有初始化方法 ==========

    /**
     * 设置场景布局
     * 
     * 创建并布置游戏的所有区域和UI元素。
     * 
     * 布局内容：
     * 1. 主牌区 (PlayField): 透明背景，位于上方
     * 2. 备用牌区 (Reserve): 半透明背景，位于左下角
     * 3. 手牌堆 (Stack): 半透明背景，位于右下角
     * 4. 撤销按钮 (UNDO): 文字按钮，位于手牌堆附近
     * 
     * @note 此方法在 init() 中调用
     */
    void setupLayout();

    /**
     * 设置触摸事件监听器
     * 
     * 创建并注册触摸监听器，处理用户的卡牌点击事件。
     * 
     * 监听逻辑：
     * 1. 创建单点触摸监听器
     * 2. 设置触摸事件回调函数
     * 3. 检测触摸点是否在卡牌包围盒内
     * 4. 按优先级检查备用牌区和主牌区
     * 5. 触发相应的回调函数
     * 
     * @note 此方法在 init() 中调用
     * @note 使用吞噬触摸事件，防止穿透到下层
     */
    void setupTouchListener();

private:
    // ========== 游戏区域容器 ==========

    /**
     * 主牌区容器
     * 
     * 用于放置主牌区的所有卡牌。
     * 位于屏幕上方，占据大部分空间。
     * 
     * 特性：
     * - 背景为透明色（或半透明），显示场景背景
     * - 卡牌可能相互遮挡
     * - 用户可以点击未被遮挡的卡牌
     * 
     * @note 使用 Tag 100 便于识别
     */
    cocos2d::LayerColor* _playFieldArea = nullptr;

    /**
     * 备用牌区容器
     * 
     * 用于放置备用牌区的所有卡牌。
     * 位于屏幕左下角。
     * 
     * 特性：
     * - 背景为半透明紫色（或其他颜色）
     * - 卡牌水平居中排列
     * - 只能点击最上层的卡牌
     * 
     * @note 使用 Tag 100 便于识别
     */
    cocos2d::LayerColor* _reserveArea = nullptr;

    /**
     * 手牌堆容器
     * 
     * 用于放置已收集的卡牌。
     * 位于屏幕右下角。
     * 
     * 特性：
     * - 背景为半透明紫色（或其他颜色）
     * - 所有卡牌堆叠在同一位置
     * - 最上层是最近收集的卡牌
     * 
     * @note 使用 Tag 101 便于识别
     */
    cocos2d::LayerColor* _stackArea = nullptr;

    // ========== 事件回调函数 ==========

    /**
     * 备用牌区卡牌点击回调
     * 
     * 当用户点击备用牌区的卡牌时触发。
     * 参数为被点击卡牌的 ID。
     * 
     * @note 由控制器通过 setOnReserveCardClick() 设置
     */
    std::function<void(int)> _onReserveCardClick;

    /**
     * 主牌区卡牌点击回调
     * 
     * 当用户点击主牌区的卡牌时触发。
     * 参数为被点击卡牌的 ID。
     * 
     * @note 由控制器通过 setOnPlayfieldCardClick() 设置
     */
    std::function<void(int)> _onPlayfieldCardClick;

    /**
     * 撤销按钮点击回调
     * 
     * 当用户点击 UNDO 按钮时触发。
     * 无参数。
     * 
     * @note 由控制器通过 setOnUndoClick() 设置
     */
    std::function<void()> _onUndoClick;
};

#endif // __GAME_SCENE_H__