/**
 * GameModelFromLevelGenerator.h
 * 
 * 游戏模型生成器服务
 * 
 * 此类提供静态服务方法，负责从关卡配置数据生成运行时游戏模型。
 * 作为 Service 层，它处理数据转换和对象创建的业务逻辑。
 * 
 * 主要功能：
 * - 读取关卡配置数据（LevelConfig）
 * - 为每张卡牌分配唯一ID
 * - 创建卡牌模型对象（CardModel）
 * - 设置卡牌的初始属性（花色、点数、位置）
 * - 将卡牌分配到对应的游戏区域
 * - 生成完整的游戏数据模型（GameModel）
 * 
 * 工作流程：
 * 1. 接收关卡配置数据
 * 2. 创建空的游戏模型
 * 3. 为备用牌区、手牌堆、主牌区依次生成卡牌
 * 4. 为每张卡牌分配唯一ID和属性
 * 5. 返回填充完整的游戏模型
 * 
 * @note 此类采用静态方法设计，不需要实例化
 * @note 生成的 GameModel 对象需要调用者负责内存管理
 */

#pragma once

// ========== 项目内部头文件 ==========
#include "configs/models/LevelConfig.h"  // 关卡配置数据结构
#include "models/GameModel.h"            // 游戏运行时数据模型

/**
 * 游戏模型生成器服务类
 * 
 * 提供静态服务方法，用于将关卡配置数据转换为运行时游戏模型。
 * 
 * 设计特点：
 * - 纯静态工具类，不需要实例化
 * - 无状态设计，每次调用都是独立的
 * - 方法直接实现在头文件中（inline）
 * 
 * 使用场景：
 * - 游戏开始时，根据关卡ID加载配置并生成模型
 * - 游戏重新开始时，重新生成初始状态的模型
 * 
 * 典型用法：
 * @code
 *   // 1. 加载关卡配置
 *   LevelConfig* config = LevelConfigLoader::loadFromJson("level_1.json");
 *   
 *   // 2. 生成游戏模型
 *   GameModel* model = GameGeneratorService::generateGameModel(config);
 *   
 *   // 3. 使用模型初始化游戏
 *   gameManager->setGameModel(model);
 * @endcode
 */
class GameGeneratorService {
public:
    /**
     * 根据关卡配置生成运行时游戏模型
     * 
     * 将静态的关卡配置数据（LevelConfig）转换为可操作的游戏模型（GameModel）。
     * 为每张卡牌创建对应的 CardModel 对象，并分配唯一ID。
     * 
     * 处理流程：
     * 1. 验证配置数据的有效性
     * 2. 创建空的游戏模型对象
     * 3. 初始化卡牌ID计数器
     * 4. 生成备用牌区的所有卡牌
     * 5. 生成手牌堆的所有卡牌
     * 6. 生成主牌区的所有卡牌
     * 7. 返回填充完整的游戏模型
     * 
     * @param levelConfig 关卡配置数据指针，包含所有区域的卡牌配置
     * @return 生成的游戏模型指针，如果配置无效则返回 nullptr
     * 
     * @note 返回的 GameModel 对象由调用者负责内存管理
     * @note 每张卡牌都会被分配一个从1开始的唯一ID
     * @note 卡牌的生成顺序：备用牌区 -> 手牌堆 -> 主牌区
     * 
     * @warning 如果 levelConfig 为 nullptr，将返回 nullptr
     * 
     * @see LevelConfig
     * @see GameModel
     * @see CardModel
     */
    static GameModel* generateGameModel(LevelConfig* levelConfig) {
        // ========== 1. 参数校验 ==========
        // 如果配置数据为空，无法生成游戏模型
        if (!levelConfig) {
            CCLOG("[ERROR] Level config is null, cannot generate game model.");
            return nullptr;
        }

        // ========== 2. 创建游戏模型对象 ==========
        GameModel* gameModel = new GameModel();

        // ========== 3. 初始化卡牌ID计数器 ==========
        // 为每张卡牌分配唯一ID，从1开始递增
        int nextCardId = 0;
    
    // ========== 4. 生成备用牌区卡牌 ==========
    // 遍历配置中的所有备用牌区卡牌数据
    const auto& reserveConfigList = levelConfig->getReserveCards();

    CCLOG("[INFO] Generating %zu cards for reserve area...", reserveConfigList.size());

    for(const auto& cardData : reserveConfigList) {
        // 为卡牌分配新的唯一ID（递增）
        int assignedCardId = ++nextCardId;

        // 创建新的卡牌模型对象
        // 将配置中的花色整数转换为 CardSuit 枚举类型
        CardModel* newCard = new CardModel(
            assignedCardId,                    // 唯一ID
            static_cast<CardSuit>(cardData.suit),  // 花色（枚举）
            cardData.face                      // 点数
        );

        // 设置卡牌的初始物理位置（来自配置）
        newCard->setPosition(cardData.physicalPosition.x, cardData.physicalPosition.y);

        // 将卡牌添加到游戏模型的备用牌区列表
        gameModel->reserveCards.push_back(newCard);
    }
    
    // ========== 5. 生成手牌堆卡牌 ==========
    // 遍历配置中的所有手牌堆卡牌数据
    const auto& stackConfigList = levelConfig->getStackCards();

    CCLOG("[INFO] Generating %zu cards for stack area...", stackConfigList.size());

    for(const auto& cardData : stackConfigList) {
        // 为卡牌分配新的唯一ID（递增）
        int assignedCardId = ++nextCardId;

        // 创建新的卡牌模型对象
        // 将配置中的花色整数转换为 CardSuit 枚举类型
        CardModel* newCard = new CardModel(
            assignedCardId,                    // 唯一ID
            static_cast<CardSuit>(cardData.suit),  // 花色（枚举）
            cardData.face                      // 点数
        );

        // 设置卡牌的初始物理位置（来自配置）
        newCard->setPosition(cardData.physicalPosition.x, cardData.physicalPosition.y);

        // 将卡牌添加到游戏模型的手牌堆列表
        gameModel->stackCards.push_back(newCard);
    }
    
            // ========== 6. 生成主牌区卡牌 ==========
            // 遍历配置中的所有主牌区卡牌数据
            const auto& playfieldConfigList = levelConfig->getPlayfieldCards();

            CCLOG("[INFO] Generating %zu cards for playfield area...", playfieldConfigList.size());

            for(const auto& cardData : playfieldConfigList) {
                // 为卡牌分配新的唯一ID（递增）
                int assignedCardId = ++nextCardId;

                // 创建新的卡牌模型对象
                // 将配置中的花色整数转换为 CardSuit 枚举类型
                CardModel* newCard = new CardModel(
                    assignedCardId,                    // 唯一ID
                    static_cast<CardSuit>(cardData.suit),  // 花色（枚举）
                    cardData.face                      // 点数
                );

                // 设置卡牌的初始物理位置（来自配置）
                newCard->setPosition(cardData.physicalPosition.x, cardData.physicalPosition.y);

                // 将卡牌添加到游戏模型的主牌区列表
                gameModel->playfieldCards.push_back(newCard);
            }

            // ========== 7. 返回生成的游戏模型 ==========
            CCLOG("[INFO] Game model generated successfully. Total cards: %d", nextCardId);
            CCLOG("[INFO]   - Reserve cards: %zu", gameModel->reserveCards.size());
            CCLOG("[INFO]   - Stack cards: %zu", gameModel->stackCards.size());
            CCLOG("[INFO]   - Playfield cards: %zu", gameModel->playfieldCards.size());

            return gameModel;
        }
    };