/**
 * LevelConfig.h
 * 
 * 关卡配置数据模型
 * 
 * 此文件定义了关卡配置相关的数据结构，包括：
 * - CardData: 单张卡牌的配置数据（点数、花色、位置）
 * - LevelConfig: 完整关卡的配置数据（主牌区、备用牌区、手牌堆）
 * 
 * 这些数据结构用于从配置文件中加载关卡数据，并在游戏初始化时使用。
 */

#pragma once

#include "cocos2d.h"

/**
 * 卡牌数据结构
 * 
 * 存储单张卡牌的配置信息，用于从配置文件加载数据。
 * 
 * 成员说明：
 * - face: 卡牌点数（1-13，分别代表 A, 2-10, J, Q, K）
 * - suit: 卡牌花色（0-3，分别代表黑桃、红心、梅花、方块）
 * - physicalPosition: 卡牌在游戏场景中的初始物理位置坐标
 */
struct CardData
{
    int face = 0;                           // 卡牌点数，默认为 0
    int suit = 0;                           // 卡牌花色，默认为 0
    cocos2d::Vec2 physicalPosition;         // 卡牌的物理位置坐标
};

/**
 * 关卡配置类
 * 
 * 存储完整关卡的所有卡牌配置数据。
 * 关卡分为三个区域：
 * - Playfield（主牌区）: 游戏主要的卡牌放置区域
 * - Reserve（备用牌区）: 存放玩家可选择的备用卡牌
 * - Stack（手牌堆）: 存放已经收集的卡牌
 * 
 * 此类提供添加和获取各区域卡牌数据的接口。
 */
class LevelConfig
{
public:

    /**
     * 默认构造函数
     * 初始化一个空的关卡配置对象
     */
    LevelConfig::LevelConfig()
    {
    }

    /**
     * 析构函数
     * 清理关卡配置对象占用的资源
     */
    LevelConfig::~LevelConfig()
    {
    }

    /**
     * 添加主牌区卡牌数据
     * 
     * 将一张卡牌的配置数据添加到主牌区列表中。
     * 主牌区是游戏中主要的卡牌放置区域。
     * 
     * @param newCardData 要添加的卡牌数据结构，包含点数、花色和位置信息
     */
    void LevelConfig::addPlayfieldCard(const CardData& newCardData)
    {
        _playfieldCards.push_back(newCardData);
    }

    /**
     * 添加备用牌区卡牌数据
     * 
     * 将一张卡牌的配置数据添加到备用牌区列表中。
     * 备用牌区用于存放玩家可选择使用的备用卡牌。
     * 
     * @param newCardData 要添加的卡牌数据结构，包含点数、花色和位置信息
     */
    void LevelConfig::addReserveCard(const CardData& newCardData)
    {
        _reserveCards.push_back(newCardData);
    }

    /**
     * 添加手牌堆卡牌数据
     * 
     * 将一张卡牌的配置数据添加到手牌堆列表中。
     * 手牌堆用于存放已经收集的卡牌。
     * 
     * @param newCardData 要添加的卡牌数据结构，包含点数、花色和位置信息
     */
    void LevelConfig::addStackCard(const CardData& newCardData)
    {
        _stackCards.push_back(newCardData);
    }

    /**
     * 获取主牌区的所有卡牌数据
     * 
     * 返回主牌区卡牌数据列表的常量引用。
     * 使用常量引用可以避免数据拷贝，同时防止调用者修改原始数据。
     * 
     * @return 主牌区卡牌数据的常量引用
     */
    const std::vector<CardData>& getPlayfieldCards() const { 
        return _playfieldCards; 
    }

    /**
     * 获取备用牌区的所有卡牌数据
     * 
     * 返回备用牌区卡牌数据列表的常量引用。
     * 使用常量引用可以避免数据拷贝，同时防止调用者修改原始数据。
     * 
     * @return 备用牌区卡牌数据的常量引用
     */
    const std::vector<CardData>& getReserveCards() const { 
        return _reserveCards; 
    }

    /**
     * 获取手牌堆的所有卡牌数据
     * 
     * 返回手牌堆卡牌数据列表的常量引用。
     * 使用常量引用可以避免数据拷贝，同时防止调用者修改原始数据。
     * 
     * @return 手牌堆卡牌数据的常量引用
     */
    const std::vector<CardData>& getStackCards() const { 
        return _stackCards; 
    }

private:
    // ========== 关卡数据存储 ==========

    /**
     * 主牌区卡牌数据列表
     * 存储主牌区所有卡牌的配置信息
     */
    std::vector<CardData> _playfieldCards;

    /**
     * 备用牌区卡牌数据列表
     * 存储备用牌区所有卡牌的配置信息
     */
    std::vector<CardData> _reserveCards;

    /**
     * 手牌堆卡牌数据列表
     * 存储手牌堆所有卡牌的配置信息
     */
    std::vector<CardData> _stackCards;
};