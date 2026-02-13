/**
 * CardModel.h
 * 
 * 卡牌数据模型头文件
 * 
 * 此文件定义了卡牌的核心数据结构和行为。
 * 主要内容包括：
 * - CardSuit: 卡牌花色枚举（红心、方块、梅花、黑桃）
 * - CardModel: 卡牌模型类，存储卡牌的所有属性和状态
 * 
 * CardModel 是 MVC 架构中的 Model 层，只包含数据和简单的业务逻辑，
 * 不包含任何视图渲染或用户交互相关的代码。
 */

#pragma once

/**
 * 卡牌花色枚举
 * 
 * 定义了标准扑克牌的四种花色。
 * 使用 enum class 提供类型安全和作用域隔离。
 * 
 * 花色说明：
 * - HEARTS (红心): 红色花色，符号 ?
 * - DIAMONDS (方块): 红色花色，符号 ?
 * - CLUBS (梅花): 黑色花色，符号 ?
 * - SPADES (黑桃): 黑色花色，符号 ?
 * 
 * @note 枚举值从 0 开始，便于数组索引和数据存储
 */
enum class CardSuit {
    HEARTS = 0,      // 红心 ? (红色)
    DIAMONDS = 1,    // 方块 ? (红色)
    CLUBS = 2,       // 梅花 ? (黑色)
    SPADES = 3       // 黑桃 ? (黑色)
};

/**
 * 卡牌模型类
 * 
 * 表示游戏中的一张扑克牌，存储卡牌的所有属性和状态。
 * 
 * 卡牌属性：
 * - ID: 唯一标识符，用于在游戏中追踪特定卡牌
 * - 花色 (Suit): 红心、方块、梅花、黑桃
 * - 点数 (Face): 1-13，分别代表 A, 2-10, J, Q, K
 * - 朝向状态: 正面朝上或背面朝上
 * - 位置: 卡牌在游戏场景中的物理坐标
 * 
 * 此类提供了卡牌的基本操作，如翻转、位置设置、属性查询等。
 * 
 * @note 作为纯数据模型，此类不包含任何渲染或视图相关的逻辑
 */
class CardModel
{
public:
    /**
     * 构造函数
     * 
     * 创建一张新的卡牌，初始状态为背面朝上。
     * 
     * @param id 卡牌的唯一标识符，用于在游戏中追踪卡牌
     * @param suit 卡牌的花色（红心、方块、梅花、黑桃）
     * @param face 卡牌的点数（1-13，分别代表 A, 2-10, J, Q, K）
     * 
     * @note 卡牌初始位置为 (0, 0)，初始状态为背面朝上
     */
    CardModel(int id, CardSuit suit, int face);

    // ========== 位置管理 ==========
    // 管理卡牌在游戏场景中的物理坐标位置

    /**
     * 设置卡牌的物理位置
     * 
     * 设置卡牌在游戏场景中的 2D 坐标位置。
     * 这个位置通常对应 Cocos2d-x 场景中的像素坐标。
     * 
     * @param x 水平坐标（X 轴）
     * @param y 垂直坐标（Y 轴）
     */
    void setPosition(float x, float y) { _x = x; _y = y; }

    /**
     * 获取卡牌的水平坐标
     * @return 卡牌的 X 坐标值
     */
    float getX() const { return _x; }

    /**
     * 获取卡牌的垂直坐标
     * @return 卡牌的 Y 坐标值
     */
    float getY() const { return _y; }

    // 添加获取 ID 的方法
    int getId() const { return _id; }

    CardSuit getSuit() const { return _suit; }
    int getFace() const { return _face; }

    // 翻转卡牌
    void flip();
    void setFaceUp(bool faceUp);
    bool isFaceUp() const { return _isFaceUp; }

    // 判断花色颜色
    bool isRed() const;
    bool isBlack() const;

private:
    int _id;  // 唯一ID
    CardSuit _suit;
    int _face;
    bool _isFaceUp;
    float _x = 0;
    float _y = 0;
};