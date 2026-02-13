#include "GameScene.h"
#include "views/CardView.h"

USING_NS_CC;

/**
 * 创建游戏场景
 * @return 返回新创建的游戏场景实例
 */
Scene* GameScene::createScene()
{
    return GameScene::create();
}

/**
 * 初始化游戏场景
 * 负责设置场景的基本布局和交互监听器
 * @return 初始化成功返回 true，失败返回 false
 */
bool GameScene::init()
{
    // 调用父类初始化方法
    if (!Scene::init())
        return false;

    // 初始化所有布局元素（牌区、按钮等）
    setupLayout();

    // 设置触摸事件监听器，处理用户点击交互
    setupTouchListener();

    return true;
}

/**
 * 设置游戏场景的布局
 * 创建并布置主牌区、备用牌区、手牌堆区域和回退按钮
 */
void GameScene::setupLayout()
{
    // 获取屏幕可见区域尺寸和原点坐标
    auto screenVisibleSize = Director::getInstance()->getVisibleSize();
    Vec2 screenOrigin = Director::getInstance()->getVisibleOrigin();

    // ========== 0. 创建背景图片 ==========
    // 背景图片路径（请根据实际情况修改）
    const std::string BACKGROUND_IMAGE_PATH = "D:/SolitaireGame/Resources/background.png";

    auto backgroundSprite = Sprite::create(BACKGROUND_IMAGE_PATH);
    if (backgroundSprite) {
        // 获取背景图片的原始尺寸
        Size backgroundSize = backgroundSprite->getContentSize();

        // 设置背景位置为屏幕中心
        backgroundSprite->setPosition(Vec2(
            screenOrigin.x + screenVisibleSize.width / 2,
            screenOrigin.y + screenVisibleSize.height / 2
        ));

        // 等比例缩放以填充屏幕
        float scaleX = screenVisibleSize.width / backgroundSize.width;
        float scaleY = screenVisibleSize.height / backgroundSize.height;
         float fillScale = std::max(scaleX, scaleY); // 使用较大的缩放比例，确保填满屏幕
         backgroundSprite->setScale(fillScale);

        // 将背景添加到场景（ZOrder 为 -100，确保在最底层）
        const int BACKGROUND_Z_ORDER = -100;
        this->addChild(backgroundSprite, BACKGROUND_Z_ORDER);

        CCLOG("[INFO] Background image loaded successfully: %s", BACKGROUND_IMAGE_PATH.c_str());
    } else {
        CCLOG("[WARNING] Failed to load background image: %s", BACKGROUND_IMAGE_PATH.c_str());
    }

    // ========== 1. 创建主牌区 (PlayField) ==========
    // 使用半透明背景，让背景图片可见
    const float PLAYFIELD_WIDTH = 1080.0f;
    const float PLAYFIELD_HEIGHT = 1500.0f;
    const Color4B PLAYFIELD_COLOR(0, 0, 0, 0); // 完全透明，或者使用 (139, 69, 19, 128) 半透明棕色

    _playFieldArea = LayerColor::create(PLAYFIELD_COLOR, PLAYFIELD_WIDTH, PLAYFIELD_HEIGHT);
    _playFieldArea->setPosition(Vec2(screenOrigin.x, screenOrigin.y + 580));
    this->addChild(_playFieldArea);

    // ========== 2. 创建备用牌区 (Reserve) ==========
    // 紫色半透明背景，位于屏幕左下角
    const float RESERVE_WIDTH = 540.0f;
    const float RESERVE_HEIGHT = 580.0f;
    const Color4B RESERVE_COLOR(100, 0, 150, 255); // 紫色半透明
    const int RESERVE_TAG = 100; // Tag 用于在 Controller 中快速获取该区域

    _reserveArea = LayerColor::create(RESERVE_COLOR, RESERVE_WIDTH, RESERVE_HEIGHT);
    _reserveArea->setPosition(Vec2(screenOrigin.x, screenOrigin.y));
    _reserveArea->setTag(RESERVE_TAG);
    this->addChild(_reserveArea);

    // ========== 3. 创建手牌堆区 (Stack) ==========
    // 紫色半透明背景，位于屏幕右下角
    const float STACK_WIDTH = 540.0f;
    const float STACK_HEIGHT = 580.0f;
    const Color4B STACK_COLOR(100, 0, 150, 255); // 紫色半透明
    const int STACK_TAG = 101; // Tag 用于在 Controller 中快速获取该区域

    _stackArea = LayerColor::create(STACK_COLOR, STACK_WIDTH, STACK_HEIGHT);
    _stackArea->setPosition(Vec2(screenOrigin.x + 540, screenOrigin.y));
    _stackArea->setTag(STACK_TAG);
    this->addChild(_stackArea);

    // ========== 4. 创建回退按钮 ==========
    // 创建按钮文本标签
    const std::string UNDO_BUTTON_TEXT = "UNDO";
    const std::string UNDO_BUTTON_FONT = "Arial";
    const float UNDO_BUTTON_FONT_SIZE = 48.0f;

    auto undoButtonLabel = Label::createWithSystemFont(UNDO_BUTTON_TEXT, UNDO_BUTTON_FONT, UNDO_BUTTON_FONT_SIZE);

    // 创建可点击的菜单项，并绑定回调函数
    auto undoMenuItem = MenuItemLabel::create(undoButtonLabel, [this](Ref* sender) {
        // 如果设置了回退回调函数，则执行
        if (_onUndoClick) {
            _onUndoClick();
        }
    });

    // 设置按钮位置
    const Vec2 UNDO_BUTTON_POSITION(1000, 250);
    undoMenuItem->setPosition(UNDO_BUTTON_POSITION);

    // 创建菜单并添加到场景
    auto undoMenu = Menu::create(undoMenuItem, nullptr);
    undoMenu->setPosition(Vec2::ZERO);
    const int MENU_Z_ORDER = 1000; // 使用较高的 ZOrder 确保菜单显示在最上层
    this->addChild(undoMenu, MENU_Z_ORDER);
}

/**
 * 根据游戏模型初始化游戏视图
 * 清除所有区域的旧卡牌，并根据模型数据重新创建和放置卡牌
 * @param model 游戏数据模型，包含所有卡牌的状态和位置信息
 */
void GameScene::initGameView(GameModel* model)
{
    // 参数校验：如果模型为空，直接返回
    if (!model) return;

    // 清除所有区域中的旧卡牌视图
    _playFieldArea->removeAllChildren();
    _reserveArea->removeAllChildren();
    _stackArea->removeAllChildren();

    // ========== 1. 初始化主牌区卡牌 ==========
    // 遍历主牌区的所有卡牌，创建视图并放置到对应位置
    for (auto cardModel : model->playfieldCards) {
        // 根据卡牌模型创建视图
        auto cardSprite = CardView::create(cardModel);

        // 使用卡牌模型中保存的坐标位置
        Vec2 cardPosition(cardModel->getX(), cardModel->getY());
        cardSprite->setPosition(cardPosition);

        // 将卡牌添加到主牌区
        _playFieldArea->addChild(cardSprite);
    }

    // ========== 2. 初始化备用牌区卡牌 ==========
    // 备用牌区的卡牌水平居中排列，间隔一定距离
    const Vec2 RESERVE_CENTER_POSITION(179, 119); // 备用牌区中心点位置
    const float RESERVE_CARD_INTERVAL = 30.0f;    // 卡牌之间的水平间距
    int totalReserveCards = model->reserveCards.size();

    for (int cardIndex = 0; cardIndex < totalReserveCards; ++cardIndex) {
        auto cardModel = model->reserveCards[cardIndex];
        auto cardSprite = CardView::create(cardModel);
        _reserveArea->addChild(cardSprite);

        // 计算卡牌的水平偏移量，使所有卡牌居中对齐
        // 公式：(当前索引 - 中心索引) * 间距
        float horizontalOffset = (cardIndex - (totalReserveCards - 1) / 2.0f) * RESERVE_CARD_INTERVAL;
        Vec2 cardPosition(RESERVE_CENTER_POSITION.x + horizontalOffset, RESERVE_CENTER_POSITION.y);
        cardSprite->setPosition(cardPosition);
    }

    // ========== 3. 初始化手牌堆卡牌 ==========
    // 手牌堆中的所有卡牌堆叠在同一位置
    Vec2 stackCardPosition = getStackCardPosition();

    for (auto cardModel : model->stackCards) {
        auto cardSprite = CardView::create(cardModel);
        _stackArea->addChild(cardSprite);

        // 所有手牌堆的卡牌都放在相同位置，形成堆叠效果
        cardSprite->setPosition(stackCardPosition);
    }
}


/**
 * 设置触摸事件监听器
 * 处理用户点击卡牌的交互，支持备用牌区和主牌区的卡牌点击检测
 */
void GameScene::setupTouchListener()
{
    // 创建单点触摸监听器
    auto touchListener = EventListenerTouchOneByOne::create();

    // 设置吞噬触摸事件，防止触摸穿透到下层节点
    touchListener->setSwallowTouches(true);

    // 设置触摸开始回调函数
    touchListener->onTouchBegan = [this](Touch* touch, Event* event) {
        // 获取触摸点在世界坐标系中的位置
        Vec2 touchLocationInWorld = touch->getLocation();

        // 输出日志，记录点击位置，便于调试
        CCLOG("Touch detected at: (%f, %f)", touchLocationInWorld.x, touchLocationInWorld.y);

        // ========== 1. 检测备用牌区的点击 ==========
        // 从顶层往下遍历，确保先检测到上层的卡牌
        auto& reserveChildNodes = _reserveArea->getChildren();
        for (ssize_t childIndex = reserveChildNodes.size() - 1; childIndex >= 0; --childIndex) {
            auto childNode = reserveChildNodes.at(childIndex);

            // 尝试转换为卡牌视图
            CardView* cardSprite = dynamic_cast<CardView*>(childNode);
            if (!cardSprite) continue; // 如果不是卡牌视图，跳过

            // 将触摸点转换为卡牌父节点的局部坐标
            Vec2 touchLocationInParent = cardSprite->getParent()->convertToNodeSpace(touchLocationInWorld);

            // 检测触摸点是否在卡牌的包围盒内
            if (cardSprite->getBoundingBox().containsPoint(touchLocationInParent)) {
                // 如果设置了备用牌区点击回调，则执行
                if (_onReserveCardClick) {
                    int clickedCardId = cardSprite->getCard()->getId();
                    _onReserveCardClick(clickedCardId);
                }
                return true; // 返回 true 表示处理了该触摸事件
            }
        }

        // ========== 2. 检测主牌区的点击 ==========
        // 从顶层往下遍历，确保先检测到上层的卡牌
        auto& playfieldChildNodes = _playFieldArea->getChildren();
        for (ssize_t childIndex = playfieldChildNodes.size() - 1; childIndex >= 0; --childIndex) {
            auto childNode = playfieldChildNodes.at(childIndex);

            // 尝试转换为卡牌视图
            CardView* cardSprite = dynamic_cast<CardView*>(childNode);
            if (!cardSprite) continue; // 如果不是卡牌视图，跳过

            // 将触摸点转换为卡牌父节点的局部坐标
            Vec2 touchLocationInParent = cardSprite->getParent()->convertToNodeSpace(touchLocationInWorld);

            // 检测触摸点是否在卡牌的包围盒内
            if (cardSprite->getBoundingBox().containsPoint(touchLocationInParent)) {
                // 如果设置了主牌区点击回调，则执行
                if (_onPlayfieldCardClick) {
                    int clickedCardId = cardSprite->getCard()->getId();
                    _onPlayfieldCardClick(clickedCardId);
                }
                return true; // 返回 true 表示处理了该触摸事件
            }
        }

        // 如果没有点击到任何卡牌，返回 false
        return false;
    };

    // 将触摸监听器添加到事件分发器中，并关联到当前场景
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, this);
}

/**
 * 根据卡牌 ID 查找对应的卡牌视图
 * 按照优先级搜索各个区域：主牌区 -> 备用牌区 -> 手牌堆 -> 场景根节点（动画中的卡牌）
 * @param id 要查找的卡牌的唯一标识符
 * @return 找到的卡牌视图指针，如果未找到则返回 nullptr
 */
CardView* GameScene::getCardSpriteById(int id)
{
    // ========== 1. 搜索主牌区 ==========
    for (auto childNode : _playFieldArea->getChildren()) {
        auto cardSprite = dynamic_cast<CardView*>(childNode);
        if (cardSprite && cardSprite->getCard()->getId() == id) {
            return cardSprite;
        }
    }

    // ========== 2. 搜索备用牌区 ==========
    for (auto childNode : _reserveArea->getChildren()) {
        auto cardSprite = dynamic_cast<CardView*>(childNode);
        if (cardSprite && cardSprite->getCard()->getId() == id) {
            return cardSprite;
        }
    }

    // ========== 3. 搜索手牌堆 ==========
    for (auto childNode : _stackArea->getChildren()) {
        auto cardSprite = dynamic_cast<CardView*>(childNode);
        if (cardSprite && cardSprite->getCard()->getId() == id) {
            return cardSprite;
        }
    }

    // ========== 4. 搜索场景根节点 ==========
    // 用于查找正在执行动画的卡牌（它们可能临时从区域中移出，直接挂在场景下）
    for (auto childNode : this->getChildren()) {
        auto cardSprite = dynamic_cast<CardView*>(childNode);
        if (cardSprite && cardSprite->getCard()->getId() == id) {
            return cardSprite;
        }
    }

    // 如果在所有区域都未找到，返回空指针
    return nullptr;
}

/**
 * 获取手牌堆中卡牌的位置
 * 手牌堆中的所有卡牌都堆叠在这个固定位置
 * @return 手牌堆卡牌的位置坐标（相对于手牌堆区域的局部坐标）
 */
Vec2 GameScene::getStackCardPosition() const
{
    // 手牌堆卡牌的固定位置坐标
    const float STACK_CARD_X = 160.0f;
    const float STACK_CARD_Y = 119.0f;

    return Vec2(STACK_CARD_X, STACK_CARD_Y);
}

/**
 * 更新备用牌区的卡牌布局
 * 根据当前备用牌区的卡牌数量，重新计算每张卡牌的位置并执行动画移动
 * 卡牌将以居中对齐的方式水平排列
 * @param model 游戏数据模型，包含备用牌区的卡牌列表
 */
void GameScene::updateReserveLayout(GameModel* model)
{
    // 参数校验：如果模型为空，直接返回
    if (!model) return;

    // 备用牌区卡牌的布局参数
    const Vec2 RESERVE_CENTER_POSITION(179, 119);   // 备用牌区中心点位置
    const float RESERVE_CARD_INTERVAL = 30.0f;      // 卡牌之间的水平间距
    const float ANIMATION_DURATION = 0.2f;          // 移动动画持续时间（秒）

    int totalReserveCards = model->reserveCards.size();

    // 遍历备用牌区的所有卡牌，更新其位置
    for (int cardIndex = 0; cardIndex < totalReserveCards; ++cardIndex) {
        int cardId = model->reserveCards[cardIndex]->getId();

        // 根据卡牌 ID 查找对应的视图
        CardView* cardSprite = getCardSpriteById(cardId);

        // 确保卡牌视图存在且确实在备用牌区中
        if (cardSprite && cardSprite->getParent() == _reserveArea) {
            // 计算卡牌的水平偏移量，使所有卡牌居中对齐
            float horizontalOffset = (cardIndex - (totalReserveCards - 1) / 2.0f) * RESERVE_CARD_INTERVAL;
            Vec2 targetPosition = Vec2(RESERVE_CENTER_POSITION.x + horizontalOffset, RESERVE_CENTER_POSITION.y);

            // 停止卡牌当前的所有动作，避免动画冲突
            cardSprite->stopAllActions();

            // 执行移动动画，平滑过渡到新位置
            auto moveAction = MoveTo::create(ANIMATION_DURATION, targetPosition);
            cardSprite->runAction(moveAction);
        }
    }
}

/**
 * 显示胜利界面
 * 游戏胜利时调用，显示 "WIN" 文字并移除所有触摸事件监听
 */
void GameScene::showVictoryUI()
{
    // 移除场景的所有事件监听器，禁止进一步的用户交互
    _eventDispatcher->removeEventListenersForTarget(this);

    // 获取屏幕可见区域尺寸，用于居中显示胜利文字
    auto screenVisibleSize = Director::getInstance()->getVisibleSize();

    // 创建胜利文字标签
    const std::string VICTORY_TEXT = "WIN";
    const std::string VICTORY_FONT = "SimHei";    // 使用黑体字体
    const float VICTORY_FONT_SIZE = 96.0f;         // 大号字体

    auto victoryLabel = Label::createWithSystemFont(VICTORY_TEXT, VICTORY_FONT, VICTORY_FONT_SIZE);

    if (victoryLabel) {
        // 设置文字颜色为白色
        victoryLabel->setColor(Color3B::WHITE);

        // 将文字放置在屏幕正中央
        Vec2 centerPosition(screenVisibleSize.width / 2, screenVisibleSize.height / 2);
        victoryLabel->setPosition(centerPosition);

        // 使用非常高的 ZOrder 确保文字显示在所有元素之上
        const int VICTORY_LABEL_Z_ORDER = 9999;
        this->addChild(victoryLabel, VICTORY_LABEL_Z_ORDER);
    }
}