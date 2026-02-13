
#include "AppDelegate.h"
#include "views/GameScene.h"
#include "controllers/GameController.h"

// #define USE_AUDIO_ENGINE 1
// #define USE_SIMPLE_AUDIO_ENGINE 1

#if USE_AUDIO_ENGINE && USE_SIMPLE_AUDIO_ENGINE
#error "Don't use AudioEngine and SimpleAudioEngine at the same time. Please just select one in your game!"
#endif

#if USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
using namespace cocos2d::experimental;
#elif USE_SIMPLE_AUDIO_ENGINE
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
#endif

USING_NS_CC;

static cocos2d::Size designResolutionSize = cocos2d::Size(480, 320);
static cocos2d::Size smallResolutionSize = cocos2d::Size(480, 320);
static cocos2d::Size mediumResolutionSize = cocos2d::Size(1024, 768);
static cocos2d::Size largeResolutionSize = cocos2d::Size(2048, 1536);

AppDelegate::AppDelegate()
{
}

AppDelegate::~AppDelegate() 
{
#if USE_AUDIO_ENGINE
    AudioEngine::end();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::end();
#endif
}

// if you want a different context, modify the value of glContextAttrs
// it will affect all platforms
void AppDelegate::initGLContextAttrs()
{
    // set OpenGL context attributes: red,green,blue,alpha,depth,stencil,multisamplesCount
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};

    GLView::setGLContextAttrs(glContextAttrs);
}

// if you want to use the package manager to install more packages,  
// don't modify or remove this function
static int register_all_packages()
{
    return 0; //flag for packages manager
}

#

/**
 * 应用程序启动完成回调
 * 
 * 当应用程序完成启动时调用。负责初始化游戏引擎、设置窗口、
 * 配置分辨率、创建游戏场景并启动游戏控制器。
 * 
 * @return 初始化成功返回 true，失败返回 false
 */
bool AppDelegate::applicationDidFinishLaunching() {
    // ========== 1. 获取游戏引擎导演实例 ==========
    auto engineDirector = Director::getInstance();

    // ========== 2. 创建并设置游戏窗口 ==========
    // 窗口配置参数
    const std::string WINDOW_TITLE = "Test";        // 窗口标题
    const float WINDOW_POSITION_X = 0.0f;           // 窗口起始 X 坐标
    const float WINDOW_POSITION_Y = 0.0f;           // 窗口起始 Y 坐标
    const float WINDOW_WIDTH = 1080.0f;             // 窗口宽度（像素）
    const float WINDOW_HEIGHT = 2080.0f;            // 窗口高度（像素）
    const float WINDOW_SCALE = 0.5f;                // 窗口缩放比例（0.5 意味着实际显示尺寸为设计尺寸的一半）

    // 创建 OpenGL 视图窗口
    cocos2d::Rect windowRect(WINDOW_POSITION_X, WINDOW_POSITION_Y, WINDOW_WIDTH, WINDOW_HEIGHT);
    auto gameWindow = GLViewImpl::createWithRect(WINDOW_TITLE, windowRect, WINDOW_SCALE);

    // 将窗口设置给引擎导演
    engineDirector->setOpenGLView(gameWindow);

    // ========== 3. 设置设计分辨率和分辨率策略 ==========
    // 设计分辨率配置
    const float DESIGN_WIDTH = 1080.0f;             // 设计宽度
    const float DESIGN_HEIGHT = 2080.0f;            // 设计高度

    // 使用 FIXED_WIDTH 策略：保持宽度不变，高度自适应
    // 这种策略适合竖屏游戏，能在不同高度的设备上保持良好的视觉效果
    gameWindow->setDesignResolutionSize(DESIGN_WIDTH, DESIGN_HEIGHT, ResolutionPolicy::FIXED_WIDTH);

    // ========== 4. 创建游戏场景 ==========
    // 创建游戏主场景
    auto mainGameScene = GameScene::createScene();

    // 让引擎导演运行该场景
    engineDirector->runWithScene(mainGameScene);

    // ========== 5. 启动游戏控制器 ==========
    // 注意：GameScene::createScene() 返回的是 Scene*，但实际创建的是 GameScene* 对象
    // 因为 createScene() 内部调用了 GameScene::create()，所以实际是 GameScene* 被向上转型为 Scene*
    // 这里需要将其向下转型回 GameScene*，以便传递给游戏控制器
    auto gameScenePtr = dynamic_cast<GameScene*>(mainGameScene);

    if (gameScenePtr) {
        // 启动第 1 关
        const int INITIAL_LEVEL_ID = 1;
        GameController::getInstance()->startGame(gameScenePtr, INITIAL_LEVEL_ID);

        CCLOG("========================================");
        CCLOG("  Game Initialized Successfully!       ");
        CCLOG("  Starting Level: %d                   ", INITIAL_LEVEL_ID);
        CCLOG("========================================");
    } else {
        CCLOG("[ERROR] Failed to cast Scene to GameScene. Game controller not started.");
    }

    return true;
}



// This function will be called when the app is inactive. Note, when receiving a phone call it is invoked.
void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();

#if USE_AUDIO_ENGINE
    AudioEngine::pauseAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
    SimpleAudioEngine::getInstance()->pauseAllEffects();
#endif
}

// this function will be called when the app is active again
void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();

#if USE_AUDIO_ENGINE
    AudioEngine::resumeAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
    SimpleAudioEngine::getInstance()->resumeAllEffects();
#endif
}