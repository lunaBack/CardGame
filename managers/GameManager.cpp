/**
 * GameManager.cpp
 * 
 * 游戏管理器实现文件
 * 
 * 负责管理游戏核心数据模型和游戏逻辑操作。
 * 主要功能包括：
 * - 管理 GameModel 的生命周期
 * - 处理卡牌在不同区域之间的移动
 * - 验证和执行游戏规则
 * - 提供撤销操作支持
 */

#include "GameManager.h"
#include"cocos2d.h"

/**
 * 默认构造函数
 * 初始化游戏管理器，游戏模型指针初始为空
 */
GameManager::GameManager() : _model(nullptr) {}

/**
 * 析构函数
 * 负责清理游戏模型占用的内存资源
 */
GameManager::~GameManager() {
    // 如果游戏模型存在，则释放其内存
    if (_model) {
        delete _model;
        _model = nullptr;
    }
}

/**
 * 设置游戏数据模型
 * 
 * 将新的游戏模型设置给管理器。如果已存在旧模型，会先释放旧模型的内存。
 * 此方法通常在游戏开始或重新开始时调用。
 * 
 * @param model 新的游戏数据模型指针，包含所有卡牌的状态信息
 * 
 * @note 此方法会获取传入模型的所有权，并负责其内存管理
 */
void GameManager::setGameModel(GameModel* model) {
    // 如果已经存在旧的游戏模型，先删除它以避免内存泄漏
    if (_model) {
        delete _model;
    }

    // 设置新的游戏模型
    _model = model;
}

/**
 * 将备用牌区的卡牌移动到手牌堆
 * 
 * 根据卡牌 ID 在备用牌区中查找指定卡牌，并将其移动到手牌堆的顶部。
 * 这是玩家从备用牌区选择卡牌的核心操作。
 * 
 * @param cardId 要移动的卡牌的唯一标识符
 * @return 移动成功返回 true，失败返回 false
 * 
 * @note 此操作会修改游戏状态，从备用牌区移除卡牌并添加到手牌堆
 */
bool GameManager::moveReserveToStack(int cardId) {
    // ========== 1. 参数校验 ==========
    // 如果游戏模型不存在，无法进行操作
    if (!_model) {
        CCLOG("[ERROR] Game model is null, cannot move card from reserve to stack.");
        return false;
    }

    // ========== 2. 在备用牌区查找目标卡牌 ==========
    auto& reserveCardList = _model->reserveCards;

    // 遍历备用牌区的卡牌列表
    for (auto cardIterator = reserveCardList.begin(); cardIterator != reserveCardList.end(); ++cardIterator) {
        // 检查当前卡牌的 ID 是否匹配
        if ((*cardIterator)->getId() == cardId) {
            // ========== 3. 执行卡牌移动 ==========
            // 保存找到的卡牌指针
            CardModel* targetCard = *cardIterator;

            // 从备用牌区列表中移除该卡牌
            reserveCardList.erase(cardIterator);

            // 将卡牌添加到手牌堆的顶部
            _model->stackCards.push_back(targetCard);

            CCLOG("[INFO] Card %d moved from reserve to stack successfully.", cardId);
            return true;
        }
    }

    // ========== 4. 未找到目标卡牌 ==========
    CCLOG("[WARNING] Card %d not found in reserve area.", cardId);
    return false;
}

/**
 * 将主牌区的卡牌移动到手牌堆
 * 
 * 根据卡牌 ID 在主牌区中查找指定卡牌，并将其移动到手牌堆的顶部。
 * 这是玩家收集匹配卡牌的核心操作。
 * 
 * @param cardId 要移动的卡牌的唯一标识符
 * @return 移动成功返回 true，失败返回 false
 * 
 * @note 此操作会修改游戏状态，从主牌区移除卡牌并添加到手牌堆
 */
bool GameManager::movePlayfieldToStack(int cardId) {
    // ========== 1. 参数校验 ==========
    // 如果游戏模型不存在，无法进行操作
    if (!_model) {
        CCLOG("[ERROR] Game model is null, cannot move card from playfield to stack.");
        return false;
    }

    // ========== 2. 在主牌区查找目标卡牌 ==========
    auto& playfieldCardList = _model->playfieldCards;

    // 遍历主牌区的卡牌列表
    for (auto cardIterator = playfieldCardList.begin(); cardIterator != playfieldCardList.end(); ++cardIterator) {
        // 检查当前卡牌的 ID 是否匹配
        if ((*cardIterator)->getId() == cardId) {
            // ========== 3. 执行卡牌移动 ==========
            // 保存找到的卡牌指针
            CardModel* targetCard = *cardIterator;

            // 从主牌区列表中移除该卡牌
            playfieldCardList.erase(cardIterator);

            // 将卡牌添加到手牌堆的顶部
            _model->stackCards.push_back(targetCard);

            CCLOG("[INFO] Card %d moved from playfield to stack successfully.", cardId);
            return true;
        }
    }

    // ========== 4. 未找到目标卡牌 ==========
    CCLOG("[WARNING] Card %d not found in playfield area.", cardId);
    return false;
}

/**
 * 将手牌堆顶部的卡牌移回备用牌区（撤销操作）
 * 
 * 从手牌堆顶部取出一张卡牌，并将其放回备用牌区。
 * 这是实现撤销功能的核心方法。
 * 
 * 游戏规则：必须保留手牌堆中的最后一张底牌，不能撤销到只剩 0 张或负数。
 * 
 * @return 成功返回被移动卡牌的 ID，失败返回 -1
 * 
 * @note 此操作会修改游戏状态，从手牌堆移除顶部卡牌并添加到备用牌区
 */
int GameManager::moveStackToReserve() {
    // ========== 1. 参数校验 ==========
    // 如果游戏模型不存在，无法进行操作
    if (!_model) {
        CCLOG("[ERROR] Game model is null, cannot move card from stack to reserve.");
        return -1;
    }

    // ========== 2. 获取手牌堆并检查状态 ==========
    auto& stackCardList = _model->stackCards;

    // 检查手牌堆是否为空
    if (stackCardList.empty()) {
        CCLOG("[INFO] Stack is empty, cannot undo.");
        return -1;
    }

    // ========== 3. 应用游戏规则：保留底牌 ==========
    // 规则：必须保留手牌堆中的最后一张底牌，至少保持 1 张卡牌
    // 这是为了确保游戏能够继续进行
    if (stackCardList.size() <= 1) {
        CCLOG("[INFO] Cannot undo: must keep at least 1 card in stack as foundation.");
        return -1;
    }

    // ========== 4. 执行卡牌移动 ==========
    // 获取手牌堆顶部的卡牌（最后一张）
    CardModel* movedCard = stackCardList.back();

    // 从手牌堆移除顶部卡牌
    stackCardList.pop_back();

    // 将卡牌添加回备用牌区
    _model->reserveCards.push_back(movedCard);

    // 保存要返回的卡牌 ID
    int movedCardId = movedCard->getId();

    CCLOG("[INFO] Card %d moved from stack to reserve (undo operation).", movedCardId);

    // ========== 5. 返回被移动卡牌的 ID ==========
    return movedCardId;
}