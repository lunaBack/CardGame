/**
 * LevelConfigLoader.h
 * 
 * 关卡配置加载器头文件
 * 
 * 此类负责从 JSON 配置文件中加载关卡数据，并将其解析为程序可用的数据结构。
 * 主要功能包括：
 * - 读取和解析 JSON 格式的关卡配置文件
 * - 提取主牌区（Playfield）、备用牌区（Reserve）、手牌堆（Stack）的卡牌数据
 * - 解析单张卡牌的详细属性（点数、花色、位置）
 * 
 * 所有方法都是静态方法，无需创建实例即可使用。
 */

#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

// ========== 系统和框架头文件 ==========
#include "cocos2d.h"           // Cocos2d-x 核心框架
#include <cstdio>              // C 标准输入输出（文件操作）

// ========== RapidJSON 库头文件 ==========
#include "json/document.h"     // JSON 文档解析
#include "json/filereadstream.h" // 文件流读取

// ========== 项目内部头文件 ==========
#include "configs/models/LevelConfig.h" // 关卡配置数据结构
#include "models/CardModel.h"           // 卡牌数据模型

/**
 * 关卡配置加载器类
 * 
 * 提供静态方法从 JSON 文件中加载关卡配置数据。
 * 使用 RapidJSON 库进行高效的 JSON 解析。
 * 
 * 典型用法：
 * @code
 *   LevelConfig* config = LevelConfigLoader::loadFromJson("level_1.json");
 *   if (config) {
 *       // 使用配置数据初始化游戏
 *   }
 * @endcode
 */
class LevelConfigLoader
{
public:
    /**
     * 从 JSON 文件加载关卡配置
     * 
     * 打开指定的 JSON 配置文件，解析其中的关卡数据，并创建 LevelConfig 对象。
     * 文件应包含以下 JSON 结构：
     * - "Playfield": 主牌区卡牌数组
     * - "Reserve": 备用牌区卡牌数组
     * - "Stack": 手牌堆卡牌数组
     * 
     * @param filename JSON 配置文件的路径（相对路径或绝对路径）
     * @return 成功返回指向 LevelConfig 对象的指针，失败返回 nullptr
     * 
     * @note 调用者负责管理返回对象的内存（需要在适当时候 delete）
     * @warning 如果文件不存在或 JSON 格式错误，将返回 nullptr 并输出错误日志
     */
    static LevelConfig* loadFromJson(const std::string& filename);

    /**
     * 加载关卡配置的便捷方法（别名）
     * 
     * 这是 loadFromJson 的别名方法，提供更语义化的方法名。
     * 功能与 loadFromJson 完全相同。
     * 
     * @param filename JSON 配置文件的路径
     * @return 成功返回指向 LevelConfig 对象的指针，失败返回 nullptr
     * 
     * @see loadFromJson
     */
    static LevelConfig* loadLevelConfig(const std::string& filename) {
        return loadFromJson(filename);
    }

private:
    /**
     * 解析单张卡牌的数据
     * 
     * 从 JSON 对象中提取单张卡牌的所有属性，包括：
     * - CardFace: 卡牌点数（1-13，分别代表 A, 2-10, J, Q, K）
     * - CardSuit: 卡牌花色（0-3，分别代表黑桃、红心、梅花、方块）
     * - Position: 卡牌在游戏场景中的物理位置坐标 (x, y)
     * 
     * @param cardJsonObject 包含卡牌数据的 RapidJSON Value 对象
     * @return 解析后的 CardData 结构体，包含所有卡牌属性
     * 
     * @note 如果某些属性在 JSON 中缺失，将使用默认值（点数和花色为 0，位置为 (0, 0)）
     */
    static CardData parseCardData(const rapidjson::Value& cardJsonObject);
};

#endif // __LEVEL_CONFIG_LOADER_H__