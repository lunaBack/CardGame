/**
 * CardResConfig.h
 * 
 * 卡牌资源配置类
 * 
 * 此类负责管理和提供卡牌相关的所有图片资源路径。
 * 主要功能包括：
 * - 提供卡牌背面图片路径
 * - 根据卡牌属性生成大号数字图片路径
 * - 根据卡牌属性生成小号数字图片路径
 * - 根据卡牌花色生成花色图标路径
 * - 判断卡牌颜色（红色/黑色）
 * 
 * 所有方法都是静态方法，作为工具类使用，无需创建实例。
 */

#pragma once

// ========== 项目内部头文件 ==========
#include "configs/models/LevelConfig.h"  // 关卡配置（包含 CardModel 定义）
#include "cocos2d.h"                     // Cocos2d-x 框架

// ========== 标准库头文件 ==========
#include <string>                        // 字符串处理

/**
 * 卡牌资源配置类
 * 
 * 提供静态方法用于获取卡牌相关的各种图片资源路径。
 * 根据卡牌的点数和花色动态生成对应的资源文件名。
 */
class CardResConfig {

public:

    /**
     * 获取卡牌背面图片资源路径
     * 
     * 返回所有卡牌统一使用的背面图片路径。
     * 当卡牌面朝下时显示此图片。
     * 
     * @param cardBackResPath 输出参数，用于接收卡牌背面图片的完整路径
     * 
     * @note 当前使用绝对路径，建议后续改为相对路径以提高可移植性
     */
    static void getCardBackRes(std::string& cardBackResPath) {
        // 卡牌背面的通用图片路径
        const std::string CARD_BACK_IMAGE_PATH = "D:/SolitaireGame/Resources/res/card_general.png";
        cardBackResPath = CARD_BACK_IMAGE_PATH;
        return;
    }

    /**
     * 获取大号数字图片文件名
     * 
     * 根据卡牌的点数和花色生成对应的大号数字图片文件名。
     * 大号数字通常显示在卡牌的中央区域。
     * 
     * 命名规则：
     * - 红色（红心、方块）：big_red_[点数].png
     * - 黑色（黑桃、梅花）：big_black_[点数].png
     * - 特殊点数：A, J, Q, K
     * - 普通点数：2-10
     * 
     * @param card 卡牌模型指针，包含点数和花色信息
     * @return 大号数字图片的相对路径，如果花色无效则返回空字符串
     * 
     * @note 返回的是相对于资源根目录的路径
     */
    static std::string getBigNumberImageName(CardModel* card) {
        // ========== 1. 根据花色确定卡牌颜色 ==========
        std::string cardColorName;

        switch (card->getSuit()) {
        case CardSuit::HEARTS:      // 红心（红色）
        case CardSuit::DIAMONDS:    // 方块（红色）
            cardColorName = "red";
            break;
        case CardSuit::CLUBS:       // 梅花（黑色）
        case CardSuit::SPADES:      // 黑桃（黑色）
            cardColorName = "black";
            break;
        default:
            // 未知花色，返回空字符串
            return "";
        }

        // ========== 2. 构建图片路径前缀 ==========
        const std::string IMAGE_PATH_PREFIX = "res/number/big_";

        // ========== 3. 获取卡牌点数 ==========
        int cardFaceValue = card->getFace();

        // ========== 4. 根据点数生成文件名 ==========
        // 特殊点数（A, J, Q, K）和普通点数（2-10）使用不同的命名
        switch (cardFaceValue) {
        case 1:  
            // A（Ace）
            return IMAGE_PATH_PREFIX + cardColorName + "_A.png";
        case 11: 
            // J（Jack）
            return IMAGE_PATH_PREFIX + cardColorName + "_J.png";
        case 12: 
            // Q（Queen）
            return IMAGE_PATH_PREFIX + cardColorName + "_Q.png";
        case 13: 
            // K（King）
            return IMAGE_PATH_PREFIX + cardColorName + "_K.png";
        default: 
            // 普通点数（2-10）
            return IMAGE_PATH_PREFIX + cardColorName + "_" + std::to_string(cardFaceValue) + ".png";
        }
    }

    /**
     * 获取小号数字图片文件名
     * 
     * 根据卡牌的点数和花色生成对应的小号数字图片文件名。
     * 小号数字通常显示在卡牌的角落区域。
     * 
     * 命名规则：
     * - 红色（红心、方块）：small_red_[点数].png
     * - 黑色（黑桃、梅花）：small_black_[点数].png
     * - 特殊点数：A, J, Q, K
     * - 普通点数：2-10
     * 
     * @param card 卡牌模型指针，包含点数和花色信息
     * @return 小号数字图片的相对路径，如果花色无效则返回空字符串
     * 
     * @note 返回的是相对于资源根目录的路径
     */
    static std::string getSmallNumberImageName(CardModel* card) {
        // ========== 1. 根据花色确定卡牌颜色 ==========
        std::string cardColorName;

        switch (card->getSuit()) {
        case CardSuit::HEARTS:      // 红心（红色）
        case CardSuit::DIAMONDS:    // 方块（红色）
            cardColorName = "red";
            break;
        case CardSuit::CLUBS:       // 梅花（黑色）
        case CardSuit::SPADES:      // 黑桃（黑色）
            cardColorName = "black";
            break;
        default:
            // 未知花色，返回空字符串
            return "";
        }

        // ========== 2. 构建图片路径前缀 ==========
        const std::string IMAGE_PATH_PREFIX = "res/number/small_";

        // ========== 3. 获取卡牌点数 ==========
        int cardFaceValue = card->getFace();

        // ========== 4. 根据点数生成文件名 ==========
        // 特殊点数（A, J, Q, K）和普通点数（2-10）使用不同的命名
        switch (cardFaceValue) {
        case 1:  
            // A（Ace）
            return IMAGE_PATH_PREFIX + cardColorName + "_A.png";
        case 11: 
            // J（Jack）
            return IMAGE_PATH_PREFIX + cardColorName + "_J.png";
        case 12: 
            // Q（Queen）
            return IMAGE_PATH_PREFIX + cardColorName + "_Q.png";
        case 13: 
            // K（King）
            return IMAGE_PATH_PREFIX + cardColorName + "_K.png";
        default: 
            // 普通点数（2-10）
            return IMAGE_PATH_PREFIX + cardColorName + "_" + std::to_string(cardFaceValue) + ".png";
        }
    }

    /**
     * 获取花色图标图片文件名
     * 
     * 根据卡牌的花色生成对应的花色图标图片文件名。
     * 花色图标用于显示卡牌所属的花色类型。
     * 
     * 花色类型：
     * - HEARTS (红心): heart.png
     * - DIAMONDS (方块): diamond.png
     * - CLUBS (梅花): club.png
     * - SPADES (黑桃): spade.png
     * 
     * @param card 卡牌模型指针，包含花色信息
     * @return 花色图标图片的相对路径，如果花色无效则返回空字符串
     * 
     * @note 返回的是相对于资源根目录的路径
     */
    static std::string getSuitImageName(CardModel* card) {
        // 花色图片路径前缀
        const std::string SUIT_IMAGE_PATH_PREFIX = "res/suits/";

        // 根据花色返回对应的图片文件名
        switch (card->getSuit()) {
        case CardSuit::HEARTS: 
            // 红心
            return SUIT_IMAGE_PATH_PREFIX + "heart.png";
        case CardSuit::DIAMONDS: 
            // 方块
            return SUIT_IMAGE_PATH_PREFIX + "diamond.png";
        case CardSuit::CLUBS: 
            // 梅花
            return SUIT_IMAGE_PATH_PREFIX + "club.png";
        case CardSuit::SPADES: 
            // 黑桃
            return SUIT_IMAGE_PATH_PREFIX + "spade.png";
        default: 
            // 未知花色，返回空字符串
            return "";
        }
    }

    /**
     * 判断卡牌是否为红色花色
     * 
     * 检查卡牌的花色是否属于红色系（红心或方块）。
     * 在扑克牌中，红心和方块是红色花色，黑桃和梅花是黑色花色。
     * 
     * @param card 卡牌模型指针，包含花色信息
     * @return 如果是红色花色（红心或方块）返回 true，否则返回 false
     * 
     * @note 此方法常用于判断卡牌颜色以进行游戏规则验证或UI渲染
     */
    static bool isRedSuit(CardModel* card) {
        // 红心和方块是红色花色
        return (card->getSuit() == CardSuit::HEARTS || card->getSuit() == CardSuit::DIAMONDS);
    }
};
