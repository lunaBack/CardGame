/**
 * CardView.h
 * 
 * 卡牌视图头文件
 * 
 * 此类是卡牌的视觉表示，负责渲染卡牌的外观。
 * 作为 MVC 架构中的 View 层，它：
 * - 显示卡牌的背景图片
 * - 渲染卡牌的点数（大号数字在中央，小号数字在左上角）
 * - 显示卡牌的花色图标（右上角）
 * - 管理多个子精灵的布局和层级
 * 
 * 视图结构：
 * CardView 继承自 cocos2d::Node，包含以下子精灵：
 * - backgroundSprite: 卡牌背景图片
 * - centerNumberSprite: 中央大号点数
 * - topLeftNumberSprite: 左上角小号点数
 * - topRightSuitSprite: 右上角花色图标
 * 
 * 创建方式：
 * 使用静态工厂方法 create() 创建，遵循 Cocos2d-x 的对象创建模式。
 * 
 * 典型用法：
 * @code
 *   CardModel* model = new CardModel(1, CardSuit::HEARTS, 13);
 *   CardView* view = CardView::create(model);
 *   parentNode->addChild(view);
 * @endcode
 * 
 * @note 此类只负责视图渲染，不包含任何游戏逻辑
 * @note 卡牌数据由 CardModel 提供，视图不修改数据
 */

#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

// ========== 框架头文件 ==========
#include "cocos2d.h"           // Cocos2d-x 核心框架

// ========== 项目内部头文件 ==========
#include "models/CardModel.h"  // 卡牌数据模型
/**
 * 卡牌视图类
 * 
 * 负责卡牌的视觉渲染和显示。
 * 继承自 cocos2d::Node，使用 Cocos2d-x 引擎进行渲染。
 * 
 * 主要功能：
 * - 根据 CardModel 创建对应的视图
 * - 管理卡牌的所有视觉元素（背景、点数、花色）
 * - 提供对卡牌数据模型的访问接口
 * 
 * 设计特点：
 * - 纯视图类，不包含游戏逻辑
 * - 数据由 CardModel 提供，视图只读不写
 * - 使用 Cocos2d-x 的对象创建和内存管理机制
 * 
 * @note 必须使用 create() 方法创建，不要直接使用 new
 */
class CardView : public cocos2d::Node {
public:
    /**
     * 创建卡牌视图（工厂方法）
     * 
     * 使用 Cocos2d-x 的标准对象创建模式。
     * 创建并初始化卡牌视图，自动加入 autorelease 池。
     * 
     * @param cardModel 卡牌数据模型指针，包含卡牌的点数、花色等信息
     * @return 成功返回初始化完成的卡牌视图指针，失败返回 nullptr
     * 
     * @note 返回的对象已加入 autorelease 池，调用者无需手动释放
     * @note 这是创建 CardView 对象的唯一推荐方式
     * 
     * @see init
     */
    static CardView* create(CardModel* cardModel);

    /**
     * 初始化卡牌视图
     * 
     * 创建和布置卡牌的所有视觉元素：
     * - 加载并显示卡牌背景图片
     * - 创建中央大号点数精灵
     * - 创建左上角小号点数精灵
     * - 创建右上角花色图标精灵
     * 
     * @param cardModel 卡牌数据模型指针
     * @return 初始化成功返回 true，失败返回 false
     * 
     * @note 通常由 create() 方法内部调用，不需要外部直接调用
     * @note 如果背景图片加载失败，整个初始化会失败
     */
    virtual bool init(CardModel* cardModel);
    // ========== 数据访问接口 ==========

    /**
     * 获取卡牌的数据模型
     * 
     * 返回此视图关联的卡牌数据模型的指针。
     * 用于从视图获取卡牌的属性信息（ID、点数、花色等）。
     * 
     * @return 卡牌数据模型的指针
     * 
     * @note 返回的是常量指针，不应修改卡牌数据
     * @note 视图不拥有 CardModel 的所有权，不负责其内存管理
     */
    CardModel* getCard() const { return card; }

private:
    // ========== 卡牌数据 ==========

    /**
     * 卡牌数据模型指针
     * 
     * 存储此视图关联的卡牌数据模型。
     * 包含卡牌的所有属性：ID、点数、花色、位置等。
     * 
     * @note 视图不拥有此指针的所有权，不负责释放内存
     * @note 此指针在 init() 方法中设置，之后保持不变
     */
    CardModel* card;

    // ========== 视图元素（精灵） ==========

    /**
     * 卡牌背景精灵
     * 
     * 显示卡牌的背景图片（通常是卡牌的背面图案）。
     * 所有其他视觉元素都作为此精灵的子节点添加。
     * 
     * @note 这是卡牌视图的基础层，ZOrder 为 0
     */
    cocos2d::Sprite* backgroundSprite;

    /**
     * 点数精灵（已弃用）
     * 
     * 此成员变量已被拆分为 centerNumberSprite 和 topLeftNumberSprite。
     * 保留是为了向后兼容，实际上未使用。
     * 
     * @deprecated 使用 centerNumberSprite 和 topLeftNumberSprite 替代
     */
    cocos2d::Sprite* numberSprite;

    /**
     * 花色精灵（已弃用）
     * 
     * 此成员变量已被重命名为 topRightSuitSprite。
     * 保留是为了向后兼容，实际上未使用。
     * 
     * @deprecated 使用 topRightSuitSprite 替代
     */
    cocos2d::Sprite* suitSprite;
};

#endif // __CARD_VIEW_H__