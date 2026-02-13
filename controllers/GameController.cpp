#include "GameController.h"
#include "views/GameScene.h"
#include "services/GameModelFromLevelGenerator.h"

USING_NS_CC;

/**
 * 游戏控制器构造函数
 * 创建并初始化游戏管理器
 */
GameController::GameController() {
    _gameManager = new GameManager();
}

/**
 * 获取游戏控制器的单例实例
 * 采用静态局部变量实现线程安全的懒汉单例模式
 * @return 游戏控制器的全局唯一实例
 */
GameController* GameController::getInstance()
{
    static GameController controllerInstance;
    return &controllerInstance;
}

/**
 * 启动指定关卡的游戏
 * 
 * 此方法是游戏的入口点，负责完成以下初始化工作：
 * 1. 加载关卡配置文件
 * 2. 生成游戏数据模型
 * 3. 设置游戏管理器
 * 4. 初始化视图并绑定交互回调
 * 
 * @param scene 游戏场景指针
 * @param levelId 要加载的关卡编号
 */
void GameController::startGame(GameScene* scene, int levelId) {
    _gameScene = scene;

    // ========== 1. 加载关卡配置 ==========
    // 根据关卡ID构建配置文件路径并加载
    std::string configFilePath = StringUtils::format("D:/SolitaireGame/Classes/configs/models/level_%d.json", levelId);
    _config = LevelConfigLoader::loadFromJson(configFilePath);

    // 验证配置是否加载成功
    if (!_config) {
        CCLOG("[ERROR] Failed to load level configuration for level %d", levelId);
        return;
    }

    // ========== 2. 生成游戏数据模型 ==========
    // 通过服务层根据配置生成完整的游戏模型数据
    GameModel* generatedGameModel = GameGeneratorService::generateGameModel(_config);

    // ========== 3. 设置游戏管理器 ==========
    // 将生成的游戏模型交由管理器管理
    _gameManager->setGameModel(generatedGameModel);

    // ========== 4. 初始化视图并绑定事件 ==========
    if(_gameScene) {
        // 绑定备用牌区卡牌点击回调
        _gameScene->setOnReserveCardClick([this](int cardId) {
            this->handleReserveCardClick(cardId);
        });

        // 绑定主牌区卡牌点击回调
        _gameScene->setOnPlayfieldCardClick([this](int cardId) {
            this->handlePlayfieldCardClick(cardId);
        });

        // 绑定撤销按钮点击回调
        _gameScene->setOnUndoClick([this]() {
            this->undoLastMove();
        });

        // 根据游戏模型初始化视图
        _gameScene->initGameView(generatedGameModel);
    }
}


/**
 * 处理备用牌区卡牌的点击事件
 * 
 * 当用户点击备用牌区的卡牌时调用。仅允许点击最上层（最后一张）的卡牌。
 * 点击有效后，将该卡牌移动到手牌堆顶部。
 * 
 * @param cardId 被点击的卡牌的唯一标识符
 */
void GameController::handleReserveCardClick(int cardId)
{
    // ========== 1. 检查动画锁 ==========
    // 如果当前有动画正在播放，阻止新的操作
    if (_isAnimating) {
        CCLOG("[INFO] Animation in progress, reserve card click ignored.");
        return;
    }

    // ========== 2. 获取游戏数据模型 ==========
    auto gameModel = _gameManager->getGameModel();
    if (!gameModel) {
        CCLOG("[ERROR] Game model is null.");
        return;
    }

    // 获取备用牌区的卡牌列表
    auto& reserveCardList = gameModel->reserveCards;

    // 检查备用牌区是否为空
    if (reserveCardList.empty()) {
        CCLOG("[INFO] Reserve area is empty.");
        return;
    }

    // ========== 3. 验证点击的卡牌是否为最上层 ==========
    // 只允许点击备用牌区的最后一张卡牌（视图上位于最上层）
    CardModel* topReserveCard = reserveCardList.back();
    if (topReserveCard->getId() != cardId) {
        CCLOG("[INFO] Only the top card in reserve can be clicked. Card %d is not the top card.", cardId);
        return;
    }

    // ========== 4. 执行卡牌移动 ==========
    moveReserveToStack(cardId);
}

/**
 * 执行备用牌区到手牌堆的卡牌移动
 * 
 * 负责协调数据模型更新和视图动画，完成以下步骤：
 * 1. 更新数据模型
 * 2. 执行卡牌移动动画
 * 3. 更新备用牌区的其余卡牌布局
 * 
 * @param cardId 要移动的卡牌的唯一标识符
 */
void GameController::moveReserveToStack(int cardId)
{
    // 参数校验
    if (!_gameScene || !_gameManager) {
        CCLOG("[ERROR] Game scene or game manager is null.");
        return;
    }

    // ========== 1. 获取卡牌视图 ==========
    CardView* cardSprite = _gameScene->getCardSpriteById(cardId);
    if (!cardSprite) {
        CCLOG("[ERROR] Card sprite with ID %d not found.", cardId);
        return;
    }

    // ========== 2. 更新数据模型 ==========
    // 尝试在数据层面执行移动操作
    if (!_gameManager->moveReserveToStack(cardId)) {
        CCLOG("[ERROR] Failed to move card %d from reserve to stack in data model.", cardId);
        return;
    }

    // ========== 3. 将卡牌精灵移动到场景根节点 ==========
    // 在动画期间，卡牌需要挂在场景根节点下，以便跨区域移动
    Vec2 currentWorldPosition = cardSprite->getParent()->convertToWorldSpace(cardSprite->getPosition());
    cardSprite->retain(); // 防止在 removeFromParent 时被释放
    cardSprite->removeFromParent();

    _gameScene->addChild(cardSprite);
    cardSprite->setPosition(_gameScene->convertToNodeSpace(currentWorldPosition));
    cardSprite->release();

    // ========== 4. 更新备用牌区布局 ==========
    // 重新排列备用牌区剩余卡牌的位置（带动画效果）
    _gameScene->updateReserveLayout(_gameManager->getGameModel());

    // ========== 5. 计算目标位置 ==========
    // 获取手牌堆区域节点
    const int STACK_AREA_TAG = 101;
    Node* stackAreaNode = _gameScene->getChildByTag(STACK_AREA_TAG);

    // 获取卡牌在手牌堆中的局部位置
    Vec2 targetLocalPosition = _gameScene->getStackCardPosition();

    // 默认目标世界位置（作为后备）
    const Vec2 DEFAULT_STACK_WORLD_POSITION(810, 290);
    Vec2 targetWorldPosition = DEFAULT_STACK_WORLD_POSITION;

    if (stackAreaNode) {
        // 将局部位置转换为世界位置
        targetWorldPosition = stackAreaNode->convertToWorldSpace(targetLocalPosition);
    }

    // ========== 6. 设置动画锁并执行动画 ==========
    _isAnimating = true; // 加锁，防止动画期间的其他操作

    // 创建移动动画
    const float MOVE_ANIMATION_DURATION = 0.5f;
    auto moveAction = MoveTo::create(MOVE_ANIMATION_DURATION, _gameScene->convertToNodeSpace(targetWorldPosition));

    // 创建动画完成后的回调函数
    auto animationCompleteCallback = CallFunc::create([=]() {
        _isAnimating = false; // 解锁

        // 将卡牌从场景根节点移动到手牌堆区域
        if (stackAreaNode) {
            cardSprite->removeFromParent();
            stackAreaNode->addChild(cardSprite);
            cardSprite->setPosition(targetLocalPosition);
        }

        CCLOG("[INFO] Card %d successfully moved to stack top.", cardId);
    });

    // 执行动画序列
    cardSprite->runAction(Sequence::create(moveAction, animationCompleteCallback, nullptr));
}

/**
 * 处理主牌区卡牌的点击事件
 * 
 * 当用户点击主牌区的卡牌时调用。执行以下检查：
 * 1. 检查卡牌是否被其他卡牌遮挡
 * 2. 检查卡牌点数是否与手牌堆顶部卡牌相差1
 * 
 * 满足条件后，将卡牌移动到手牌堆。
 * 
 * @param cardId 被点击的卡牌的唯一标识符
 */
void GameController::handlePlayfieldCardClick(int cardId)
{
    // ========== 1. 检查动画锁 ==========
    if (_isAnimating) {
        CCLOG("[INFO] Animation in progress, playfield card click ignored.");
        return;
    }

    // ========== 2. 获取游戏数据模型 ==========
    auto gameModel = _gameManager->getGameModel();
    if (!gameModel) {
        CCLOG("[ERROR] Game model is null.");
        return;
    }

    // ========== 3. 检查手牌堆是否为空 ==========
    auto& stackCardList = gameModel->stackCards;
    if (stackCardList.empty()) {
        CCLOG("[INFO] Stack is empty, cannot match cards.");
        return;
    }

    // 获取手牌堆顶部卡牌的点数
    CardModel* topStackCard = stackCardList.back();
    int topStackCardFaceValue = topStackCard->getFace();

    // ========== 4. 检查点击的卡牌是否在主牌区 ==========
    CardModel* clickedCardModel = gameModel->getCardById(cardId);
    if (!clickedCardModel) {
        CCLOG("[ERROR] Clicked card with ID %d not found in game model.", cardId);
        return;
    }

    // ========== 5. 遮挡检测 (Occlusion Culling) ==========
    // 获取点击卡牌的视图
    CardView* clickedCardSprite = _gameScene->getCardSpriteById(cardId);
    if (!clickedCardSprite) {
        CCLOG("[ERROR] Clicked card sprite with ID %d not found.", cardId);
        return;
    }

    // 获取点击卡牌的包围盒
    Rect clickedCardBoundingBox = clickedCardSprite->getBoundingBox();
    auto& playfieldCardList = gameModel->playfieldCards;

    // 查找点击卡牌在主牌区列表中的索引
    int clickedCardIndex = -1;
    for (int i = 0; i < playfieldCardList.size(); ++i) {
        if (playfieldCardList[i]->getId() == cardId) {
            clickedCardIndex = i;
            break;
        }
    }

    // 检查点击的卡牌是否被其他卡牌遮挡
    // 遍历点击卡牌之后的所有卡牌（更高层级的卡牌）
    for (int i = clickedCardIndex + 1; i < playfieldCardList.size(); ++i) {
        CardView* otherCardSprite = _gameScene->getCardSpriteById(playfieldCardList[i]->getId());

        // 检查是否与其他卡牌的包围盒相交
        if (otherCardSprite && clickedCardBoundingBox.intersectsRect(otherCardSprite->getBoundingBox())) {
            CCLOG("[INFO] Card %d is blocked by other cards and cannot be clicked.", cardId);
            return; 
        }
    }

    // ========== 6. 点数匹配检查 ==========
    // 检查点击的卡牌点数是否与手牌堆顶部卡牌相差1
    int clickedCardFaceValue = clickedCardModel->getFace();
    int faceValueDifference = std::abs(clickedCardFaceValue - topStackCardFaceValue);

    if (faceValueDifference == 1) {
        // 点数匹配成功，执行移动
        CCLOG("[INFO] Card %d matches with stack top. Moving to stack...", cardId);
        movePlayfieldToStack(cardId);
    } else {
        // 点数不匹配
        CCLOG("[INFO] Card match failed: clicked card face %d vs stack top face %d (difference: %d)", 
              clickedCardFaceValue, topStackCardFaceValue, faceValueDifference);
    }
}

/**
 * 执行主牌区到手牌堆的卡牌移动
 * 
 * 负责协调数据模型更新和视图动画，完成以下步骤：
 * 1. 更新数据模型
 * 2. 执行卡牌移动动画
 * 3. 检查胜利条件
 * 
 * @param cardId 要移动的卡牌的唯一标识符
 */
void GameController::movePlayfieldToStack(int cardId)
{
    // 参数校验
    if (!_gameScene || !_gameManager) {
        CCLOG("[ERROR] Game scene or game manager is null.");
        return;
    }

    // ========== 1. 获取卡牌视图 ==========
    CardView* cardSprite = _gameScene->getCardSpriteById(cardId);
    if (!cardSprite) {
        CCLOG("[ERROR] Card sprite with ID %d not found.", cardId);
        return;
    }

    // ========== 2. 更新数据模型 ==========
    // 尝试在数据层面执行移动操作
    if (!_gameManager->movePlayfieldToStack(cardId)) {
        CCLOG("[ERROR] Failed to move card %d from playfield to stack in data model.", cardId);
        return;
    }

    // ========== 3. 将卡牌精灵移动到场景根节点 ==========
    // 在动画期间，卡牌需要挂在场景根节点下，以便跨区域移动
    Vec2 currentWorldPosition = cardSprite->getParent()->convertToWorldSpace(cardSprite->getPosition());
    cardSprite->retain(); // 防止在 removeFromParent 时被释放
    cardSprite->removeFromParent();

    _gameScene->addChild(cardSprite);
    cardSprite->setPosition(_gameScene->convertToNodeSpace(currentWorldPosition));
    cardSprite->release();

    // ========== 4. 计算目标位置 ==========
    // 获取手牌堆区域节点
    const int STACK_AREA_TAG = 101;
    Node* stackAreaNode = _gameScene->getChildByTag(STACK_AREA_TAG);

    // 获取卡牌在手牌堆中的局部位置
    Vec2 targetLocalPosition = _gameScene->getStackCardPosition();

    // 默认目标世界位置（作为后备）
    const Vec2 DEFAULT_STACK_WORLD_POSITION(810, 290);
    Vec2 targetWorldPosition = DEFAULT_STACK_WORLD_POSITION;

    if (stackAreaNode) {
        // 将局部位置转换为世界位置
        targetWorldPosition = stackAreaNode->convertToWorldSpace(targetLocalPosition);
    }

    // ========== 5. 设置动画锁并执行动画 ==========
    _isAnimating = true; // 加锁，防止动画期间的其他操作

    // 创建移动动画
    const float MOVE_ANIMATION_DURATION = 0.5f;
    auto moveAction = MoveTo::create(MOVE_ANIMATION_DURATION, _gameScene->convertToNodeSpace(targetWorldPosition));

    // 创建动画完成后的回调函数
    auto animationCompleteCallback = CallFunc::create([=]() {
        _isAnimating = false; // 解锁

        // 将卡牌从场景根节点移动到手牌堆区域
        if (stackAreaNode) {
            cardSprite->removeFromParent();
            stackAreaNode->addChild(cardSprite);
            cardSprite->setPosition(targetLocalPosition);
        }

        CCLOG("[INFO] Playfield card %d successfully moved to stack.", cardId);

        // ========== 6. 检查胜利条件 ==========
        this->checkVictory();
    });

    // 执行动画序列
    cardSprite->runAction(Sequence::create(moveAction, animationCompleteCallback, nullptr));
}

/**
 * 撤销上一步操作
 * 
 * 将手牌堆顶部的卡牌返回到备用牌区，恢复游戏状态到上一步。
 * 如果当前正在播放动画，则此操作会被阻止。
 * 
 * 执行步骤：
 * 1. 更新数据模型
 * 2. 执行卡牌移动动画
 * 3. 重新排列备用牌区布局
 */
void GameController::undoLastMove()
{
    // 参数校验
    if (!_gameScene || !_gameManager) {
        CCLOG("[ERROR] Game scene or game manager is null.");
        return;
    }

    // ========== 1. 检查动画锁 ==========
    // 如果正在播放动画，则不允许撤销操作，避免状态混乱
    if (_isAnimating) {
        CCLOG("[INFO] Animation in progress, undo operation blocked.");
        return;
    }

    // ========== 2. 执行数据模型的撤销操作 ==========
    // 将手牌堆顶部卡牌移回备用牌区，返回被移动卡牌的ID
    int undoneCardId = _gameManager->moveStackToReserve();
    if (undoneCardId == -1) {
        CCLOG("[INFO] Cannot undo: stack is empty or operation failed.");
        return;
    }

    // ========== 3. 获取卡牌视图 ==========
    CardView* cardSprite = _gameScene->getCardSpriteById(undoneCardId);
    if (!cardSprite) {
        CCLOG("[ERROR] Card sprite with ID %d not found.", undoneCardId);
        return;
    }

    // ========== 4. 将卡牌精灵移动到场景根节点 ==========
    // 在动画期间，卡牌需要挂在场景根节点下，以便跨区域移动
    Vec2 currentWorldPosition = cardSprite->getPosition();
    if (cardSprite->getParent()) {
        currentWorldPosition = cardSprite->getParent()->convertToWorldSpace(cardSprite->getPosition());
    }

    cardSprite->retain(); // 防止在 removeFromParent 时被释放
    cardSprite->removeFromParent();

    _gameScene->addChild(cardSprite);
    cardSprite->setPosition(_gameScene->convertToNodeSpace(currentWorldPosition));
    cardSprite->release();

    // ========== 5. 计算目标位置 ==========
    // 获取备用牌区域节点
    const int RESERVE_AREA_TAG = 100;
    Node* reserveAreaNode = _gameScene->getChildByTag(RESERVE_AREA_TAG);

    // 默认目标世界位置（作为后备）
    const Vec2 DEFAULT_RESERVE_WORLD_POSITION(270, 290);
    Vec2 targetWorldPosition = DEFAULT_RESERVE_WORLD_POSITION;

    // 备用牌区中心位置（与 GameScene 中保持一致）
    const Vec2 RESERVE_CENTER_POSITION(179, 119);

    if (reserveAreaNode) {
        // 将局部位置转换为世界位置
        targetWorldPosition = reserveAreaNode->convertToWorldSpace(RESERVE_CENTER_POSITION);
    }

    // ========== 6. 设置动画锁并执行动画 ==========
    _isAnimating = true; // 加锁，防止动画期间的其他操作

    // 创建移动动画
    const float MOVE_ANIMATION_DURATION = 0.5f;
    auto moveAction = MoveTo::create(MOVE_ANIMATION_DURATION, _gameScene->convertToNodeSpace(targetWorldPosition));

    // 创建动画完成后的回调函数
    auto animationCompleteCallback = CallFunc::create([=]() {
        _isAnimating = false; // 解锁

        // ========== 7. 将卡牌添加到备用牌区并重新排列 ==========
        if (reserveAreaNode) {
            cardSprite->removeFromParent();
            reserveAreaNode->addChild(cardSprite);

            // 重新排列备用牌区的卡牌位置（带动画效果）
            _gameScene->updateReserveLayout(_gameManager->getGameModel());
        } else {
            CCLOG("[WARNING] Could not find reserve area (Tag %d) for undo operation.", RESERVE_AREA_TAG);
        }

        CCLOG("[INFO] Undo operation completed. Card %d returned to reserve.", undoneCardId);
    });

    // 执行动画序列
    cardSprite->runAction(Sequence::create(moveAction, animationCompleteCallback, nullptr));
}

/**
 * 检查游戏胜利条件
 * 
 * 当主牌区的所有卡牌都被清空时，游戏胜利。
 * 显示胜利界面并记录日志。
 * 
 * 此方法通常在每次卡牌移动后调用。
 */
void GameController::checkVictory()
{
    // 参数校验
    if (!_gameManager || !_gameScene) {
        CCLOG("[ERROR] Game manager or game scene is null.");
        return;
    }

    // 获取当前游戏数据模型
    auto gameModel = _gameManager->getGameModel();
    if (!gameModel) {
        CCLOG("[ERROR] Game model is null.");
        return;
    }

    // ========== 检查胜利条件 ==========
    // 当主牌区没有剩余卡牌时，游戏胜利
    if (gameModel->playfieldCards.empty()) {
        // 显示胜利界面
        _gameScene->showVictoryUI();

        CCLOG("========================================");
        CCLOG("         GAME VICTORY!                 ");
        CCLOG("  All cards have been cleared!         ");
        CCLOG("========================================");
    }
}