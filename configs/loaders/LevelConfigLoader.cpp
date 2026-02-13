/**
 * LevelConfigLoader.cpp
 * 
 * 关卡配置加载器实现文件
 * 负责从 JSON 文件中读取关卡配置数据并解析为程序可用的配置对象
 */

#include "LevelConfigLoader.h"

USING_NS_CC;
using namespace rapidjson;

/**
 * 从 JSON 文件加载关卡配置
 * 
 * 此方法负责完成以下工作：
 * 1. 打开并读取 JSON 配置文件
 * 2. 解析 JSON 数据
 * 3. 将解析结果转换为 LevelConfig 对象
 * 4. 填充主牌区、备用牌区和手牌堆的卡牌数据
 * 
 * @param filename JSON 配置文件的相对路径或文件名
 * @return 成功返回配置对象指针，失败返回 nullptr
 */
LevelConfig* LevelConfigLoader::loadFromJson(const std::string& filename)
{
    // ========== 1. 获取文件完整路径 ==========
    // 使用 Cocos2d-x 的文件工具将相对路径转换为绝对路径
    std::string fullFilePath = FileUtils::getInstance()->fullPathForFilename(filename);

    // ========== 2. 打开文件 ==========
    // 以二进制只读模式打开文件（"rb" = read binary）
    FILE* filePointer = fopen(fullFilePath.c_str(), "rb");

    // 检查文件是否成功打开
    if (!filePointer) {
        CCLOG("[ERROR] Failed to open config file: %s", fullFilePath.c_str());
        return nullptr;
    }

    // ========== 3. 创建 JSON 读取流 ==========
    // 创建 64KB 的读取缓冲区以提高文件读取效率
    const size_t READ_BUFFER_SIZE = 65536; // 64 KB
    char jsonReadBuffer[READ_BUFFER_SIZE];

    // 创建文件读取流，关联文件指针和缓冲区
    FileReadStream fileInputStream(filePointer, jsonReadBuffer, sizeof(jsonReadBuffer));

    // ========== 4. 解析 JSON 数据 ==========
    // 创建 JSON 文档对象
    Document jsonDocument;

    // 从流中解析 JSON 数据到文档对象中
    jsonDocument.ParseStream(fileInputStream);

    // 关闭文件（解析完成后不再需要）
    fclose(filePointer);

    // ========== 5. 检查解析错误 ==========
    if (jsonDocument.HasParseError()) {
        CCLOG("[ERROR] JSON parse error at offset %u: %d", 
              jsonDocument.GetErrorOffset(), 
              jsonDocument.GetParseError());
        return nullptr;
    }

    // ========== 6. 创建关卡配置对象 ==========
    LevelConfig* levelConfig = new LevelConfig();

    // ========== 7. 解析主牌区 (Playfield) 配置 ==========
    // 主牌区是游戏中主要的卡牌放置区域

    // 检查 JSON 中是否存在 "Playfield" 键，且其值是数组类型
    const std::string PLAYFIELD_KEY = "Playfield";
    if (jsonDocument.HasMember(PLAYFIELD_KEY.c_str()) && jsonDocument[PLAYFIELD_KEY.c_str()].IsArray())
    {
        // 获取主牌区数组的引用
        const auto& playfieldArray = jsonDocument[PLAYFIELD_KEY.c_str()];

        CCLOG("[INFO] Loading %u cards for Playfield...", playfieldArray.Size());

        // 遍历数组中的每张卡牌配置
        for (SizeType cardIndex = 0; cardIndex < playfieldArray.Size(); cardIndex++)
        {
            // 解析单张卡牌的数据
            CardData parsedCardData = parseCardData(playfieldArray[cardIndex]);

            // 将解析的卡牌数据添加到配置对象中
            levelConfig->addPlayfieldCard(parsedCardData);
        }
    }

    // ========== 8. 解析备用牌区 (Reserve) 配置 ==========
    // 备用牌区用于存放玩家可选择的备用卡牌

    // 检查 JSON 中是否存在 "Reserve" 键，且其值是数组类型
    const std::string RESERVE_KEY = "Reserve";
    if (jsonDocument.HasMember(RESERVE_KEY.c_str()) && jsonDocument[RESERVE_KEY.c_str()].IsArray())
    {
        // 获取备用牌区数组的引用
        const auto& reserveArray = jsonDocument[RESERVE_KEY.c_str()];

        CCLOG("[INFO] Loading %u cards for Reserve...", reserveArray.Size());

        // 遍历数组中的每张卡牌配置
        for (SizeType cardIndex = 0; cardIndex < reserveArray.Size(); cardIndex++)
        {
            // 解析单张卡牌的数据
            CardData parsedCardData = parseCardData(reserveArray[cardIndex]);

            // 将解析的卡牌数据添加到配置对象中
            levelConfig->addReserveCard(parsedCardData);
        }
    }

    // ========== 9. 解析手牌堆 (Stack) 配置 ==========
    // 手牌堆用于存放已经收集的卡牌

    // 检查 JSON 中是否存在 "Stack" 键，且其值是数组类型
    const std::string STACK_KEY = "Stack";
    if (jsonDocument.HasMember(STACK_KEY.c_str()) && jsonDocument[STACK_KEY.c_str()].IsArray())
    {
        // 获取手牌堆数组的引用
        const auto& stackArray = jsonDocument[STACK_KEY.c_str()];

        CCLOG("[INFO] Loading %u cards for Stack...", stackArray.Size());

        // 遍历数组中的每张卡牌配置
        for (SizeType cardIndex = 0; cardIndex < stackArray.Size(); cardIndex++)
        {
            // 解析单张卡牌的数据
            CardData parsedCardData = parseCardData(stackArray[cardIndex]);

            // 将解析的卡牌数据添加到配置对象中
            levelConfig->addStackCard(parsedCardData);
        }
    }

    // ========== 10. 返回配置对象 ==========
    CCLOG("[INFO] Level config loaded successfully from: %s", filename.c_str());
    return levelConfig;
}

/**
 * 解析单张卡牌的数据
 * 
 * 从 JSON 对象中提取卡牌的各项属性，包括：
 * - CardFace: 卡牌点数（1-13，分别代表 A, 2-10, J, Q, K）
 * - CardSuit: 卡牌花色（0-3，分别代表黑桃、红心、梅花、方块）
 * - Position: 卡牌在游戏场景中的物理位置坐标
 * 
 * @param cardJsonObject 包含卡牌数据的 JSON 对象
 * @return 解析后的 CardData 结构体
 */
CardData LevelConfigLoader::parseCardData(const rapidjson::Value& cardJsonObject)
{
    // 创建卡牌数据结构体
    CardData cardData;

    // ========== 1. 解析卡牌点数 (CardFace) ==========
    // 点数范围：1-13（A, 2-10, J, Q, K）
    const std::string CARD_FACE_KEY = "CardFace";
    if (cardJsonObject.HasMember(CARD_FACE_KEY.c_str())) {
        cardData.face = cardJsonObject[CARD_FACE_KEY.c_str()].GetInt();
    }

    // ========== 2. 解析卡牌花色 (CardSuit) ==========
    // 花色编码：0=黑桃, 1=红心, 2=梅花, 3=方块
    const std::string CARD_SUIT_KEY = "CardSuit";
    if (cardJsonObject.HasMember(CARD_SUIT_KEY.c_str())) {
        cardData.suit = cardJsonObject[CARD_SUIT_KEY.c_str()].GetInt();
    }

    // ========== 3. 解析卡牌位置 (Position) ==========
    // 位置包含 x 和 y 两个坐标值
    const std::string POSITION_KEY = "Position";
    if (cardJsonObject.HasMember(POSITION_KEY.c_str()))
    {
        const auto& positionObject = cardJsonObject[POSITION_KEY.c_str()];

        // 提取 X 坐标（如果不存在则默认为 0.0）
        const std::string X_KEY = "x";
        float positionX = positionObject.HasMember(X_KEY.c_str()) 
                          ? positionObject[X_KEY.c_str()].GetFloat() 
                          : 0.0f;

        // 提取 Y 坐标（如果不存在则默认为 0.0）
        const std::string Y_KEY = "y";
        float positionY = positionObject.HasMember(Y_KEY.c_str()) 
                          ? positionObject[Y_KEY.c_str()].GetFloat() 
                          : 0.0f;

        // 设置卡牌的物理位置
        cardData.physicalPosition = Vec2(positionX, positionY);
    }

    return cardData;
}