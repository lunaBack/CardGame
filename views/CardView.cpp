/**
 * CardView.cpp
 * 
 * 卡牌视图实现文件
 * 
 * 此类负责卡牌的视觉渲染，是 MVC 架构中的 View 层。
 * 主要功能包括：
 * - 创建和初始化卡牌的视图表示
 * - 渲染卡牌背景
 * - 显示卡牌的点数（大号数字在中央，小号数字在左上角）
 * - 显示卡牌的花色图标（右上角）
 * - 管理卡牌的视觉元素布局
 * 
 * 视图结构：
 * - CardView (Node 根节点)
 *   ├─ backgroundSprite (背景精灵)
 *   │  ├─ centerNumberSprite (中央大数字)
 *   │  ├─ topLeftNumberSprite (左上角小数字)
 *   │  └─ topRightSuitSprite (右上角花色图标)
 * 
 * @note 此类继承自 cocos2d::Node，使用 Cocos2d-x 引擎进行渲染
 */

#include "CardView.h"
#include "configs/models/CardResConfig.h"

USING_NS_CC;

/**
 * 创建卡牌视图对象（工厂方法）
 * 
 * 使用 Cocos2d-x 的对象创建模式，创建并初始化卡牌视图。
 * 这是创建 CardView 对象的标准方式，遵循 Cocos2d-x 的内存管理机制。
 * 
 * 创建流程：
 * 1. 使用 new 创建对象
 * 2. 调用 init() 方法初始化
 * 3. 调用 autorelease() 加入自动释放池
 * 4. 返回创建的对象
 * 
 * @param cardModel 卡牌数据模型指针，包含卡牌的所有属性（点数、花色等）
 * @return 成功返回初始化完成的卡牌视图指针，失败返回 nullptr
 * 
 * @note 返回的对象已加入 autorelease 池，调用者无需手动释放
 * @note 如果初始化失败，会自动清理已创建的对象
 * 
 * @see init
 */
CardView* CardView::create(CardModel* cardModel) {
    // 创建新的卡牌视图对象
    CardView* newCardView = new CardView();

    // 尝试初始化对象
    if (newCardView && newCardView->init(cardModel)) {
        // 初始化成功，加入自动释放池
        newCardView->autorelease();
        return newCardView;
    }

    // 初始化失败，安全删除对象
    CC_SAFE_DELETE(newCardView);
    return nullptr;
}

/**
 * 初始化卡牌视图
 * 
 * 创建和布置卡牌的所有视觉元素，包括背景、点数、花色图标。
 * 
 * 视图构建流程：
 * 1. 调用父类 Node 的初始化方法
 * 2. 保存卡牌数据模型的引用
 * 3. 创建卡牌背景精灵
 * 4. 在中央创建大号点数精灵
 * 5. 在左上角创建小号点数精灵
 * 6. 在右上角创建花色图标精灵
 * 7. 设置节点的内容尺寸
 * 
 * 布局设计：
 * - 使用边距控制元素与边缘的距离
 * - 中央大数字有向下的偏移，视觉上更居中
 * - 所有子元素都添加到背景精灵上，便于统一管理
 * 
 * @param cardModel 卡牌数据模型指针，包含卡牌的点数、花色等信息
 * @return 初始化成功返回 true，失败返回 false
 * 
 * @note 所有精灵的 ZOrder 都设置为 1，确保显示在背景之上
 * @note 如果某个精灵创建失败，不会影响其他精灵的创建
 */
bool CardView::init(CardModel* cardModel) {
    // ========== 1. 调用父类初始化 ==========
    if (!Node::init()) {
        CCLOG("[ERROR] Failed to initialize Node for CardView.");
        return false;
    }

    // ========== 2. 保存卡牌数据模型引用 ==========
    this->card = cardModel;

    // ========== 3. 定义布局参数常量 ==========
    // 卡牌元素与边缘的距离
    const float CARD_EDGE_MARGIN = 15.0f;

    // 元素之间的间距（当前未使用，预留给未来扩展）
    const float ELEMENT_SPACING = 4.0f;

    // 中央大数字的向下偏移量，使其视觉上更居中
    const float CENTER_NUMBER_OFFSET_Y = -20.0f;

	// ========== 4. 创建卡牌背景精灵 ==========
	// 获取卡牌背景图片路径
	std::string cardBackImagePath = "";
	CardResConfig::getCardBackRes(cardBackImagePath);

	// 创建背景精灵
	backgroundSprite = Sprite::create(cardBackImagePath);

	// 验证背景精灵是否创建成功
	if (!backgroundSprite) {
		CCLOG("[ERROR] Failed to load card background image: %s", cardBackImagePath.c_str());
		return false;
	}

	// 设置锚点为左下角 (0, 0)，便于定位
	backgroundSprite->setAnchorPoint(Vec2(0, 0));

	// 将背景精灵添加到当前节点，ZOrder 为 0（最底层）
	this->addChild(backgroundSprite, 0);

	// 获取背景精灵的尺寸，用于后续子元素的定位
	auto backgroundSize = backgroundSprite->getContentSize();

    // ========== 5. 创建中央大号点数精灵 ==========
    // 根据卡牌数据获取大号数字图片路径
    std::string bigNumberImagePath = CardResConfig::getBigNumberImageName(cardModel);

    // 创建中央大数字精灵
    auto centerNumberSprite = Sprite::create(bigNumberImagePath);

    if (centerNumberSprite) {
        // 设置锚点为中心 (0.5, 0.5)
        centerNumberSprite->setAnchorPoint(Vec2(0.5f, 0.5f));

        // 计算中央位置，并应用向下偏移
        Vec2 centerPosition(
            backgroundSize.width * 0.5f,                           // 水平居中
            backgroundSize.height * 0.5f + CENTER_NUMBER_OFFSET_Y  // 垂直居中并向下偏移
        );
        centerNumberSprite->setPosition(centerPosition);

        // 将大数字添加到背景精灵上，ZOrder 为 1
        backgroundSprite->addChild(centerNumberSprite, 1);
    } else {
        CCLOG("[WARNING] Failed to create center number sprite for card. Image: %s", bigNumberImagePath.c_str());
    }

    // ========== 6. 创建左上角小号点数精灵 ==========
    // 根据卡牌数据获取小号数字图片路径
    std::string smallNumberImagePath = CardResConfig::getSmallNumberImageName(cardModel);

    // 创建左上角小数字精灵
    auto topLeftNumberSprite = Sprite::create(smallNumberImagePath);

    if (topLeftNumberSprite) {
        // 设置锚点为左上角 (0, 1)
        topLeftNumberSprite->setAnchorPoint(Vec2(0.0f, 1.0f));

        // 定位到左上角，距离边缘有边距
        Vec2 topLeftPosition(
            CARD_EDGE_MARGIN,                      // 距离左边缘
            backgroundSize.height - CARD_EDGE_MARGIN  // 距离上边缘
        );
        topLeftNumberSprite->setPosition(topLeftPosition);

        // 将小数字添加到背景精灵上，ZOrder 为 1
        backgroundSprite->addChild(topLeftNumberSprite, 1);
    } else {
        CCLOG("[WARNING] Failed to create top-left number sprite for card. Image: %s", smallNumberImagePath.c_str());
    }

    // ========== 7. 创建右上角花色图标精灵 ==========
    // 根据卡牌数据获取花色图标图片路径
    std::string suitImagePath = CardResConfig::getSuitImageName(cardModel);

    // 创建右上角花色图标精灵
    auto topRightSuitSprite = Sprite::create(suitImagePath);

    if (topRightSuitSprite) {
        // 设置锚点为右上角 (1, 1)
        topRightSuitSprite->setAnchorPoint(Vec2(1.0f, 1.0f));

        // 定位到右上角，距离边缘有边距
        Vec2 topRightPosition(
            backgroundSize.width - CARD_EDGE_MARGIN,   // 距离右边缘
            backgroundSize.height - CARD_EDGE_MARGIN   // 距离上边缘
        );
        topRightSuitSprite->setPosition(topRightPosition);

        // 将花色图标添加到背景精灵上，ZOrder 为 1
        backgroundSprite->addChild(topRightSuitSprite, 1);
    } else {
        CCLOG("[WARNING] Failed to create top-right suit sprite for card. Image: %s", suitImagePath.c_str());
    }

    // ========== 8. 设置节点内容尺寸 ==========
    // 将节点的尺寸设置为背景精灵的尺寸
    this->setContentSize(backgroundSize);

    CCLOG("[INFO] CardView initialized successfully for card ID %d (Face: %d, Suit: %d)", 
          cardModel->getId(), cardModel->getFace(), static_cast<int>(cardModel->getSuit()));

    return true;
}



