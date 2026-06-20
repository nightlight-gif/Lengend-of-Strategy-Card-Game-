#include "game.h"
#include "Screen.h"
#include <vector>
#include <cstdio>

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
// 網頁版不能用阻塞式無限迴圈，必須交出控制權給瀏覽器，
// 由瀏覽器每一影格回呼這個函式。
namespace {
    Game* g_gameInstance = nullptr;
    void WebFrame() { if (g_gameInstance) g_gameInstance->Tick(); }
}
#endif
Game::Game() : battleManager(nullptr), player(nullptr), currentMonster(nullptr) {}
Game::~Game() {
    Cleanup();
}

void Game::Init() {
    // 開
    InitWindow(screenWidth, screenHeight, "Dungeon Card Battle - Demo");
    SetTargetFPS(60);

    if (!IsWindowReady()) {
        fprintf(stderr, "FATAL ERROR: Could not initialize window. Check DISPLAY settings.\n");
        exit(1);
    }

#if !defined(PLATFORM_WEB)
    // 桌面：允許自由拉動視窗，並設下限避免縮到看不見。
    // web 不設 resizable：framebuffer 固定 1280x720，改由 HTML/CSS 等比例縮放 canvas，
    // 避免 raylib 在高 DPI 螢幕下動態調整 canvas 造成畫面嚴重偏移。
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetWindowMinSize(640, 360);
#endif

    // 載入 UI   
    ui.LoadResources();
    CardDatabase::initialize();
    
    // 驗證所有卡牌
    std::vector<std::string> validationErrors;
    if (!CardDatabase::validateAllCards(validationErrors)) {
        fprintf(stderr, "=== 卡牌驗證失敗 ===\n");
        for (const auto& err : validationErrors) {
            fprintf(stderr, "錯誤: %s\n", err.c_str());
        }
        fprintf(stderr, "=====================\n");
    } else {
        fprintf(stdout, "[OK] 所有卡牌驗證通過\n");
    }
}

void Game::Tick() {
    Update(); // 處理邏輯、監視按鈕
    Draw();   // 繪製畫面
}

void Game::Run() {//跑的過程
#if defined(PLATFORM_WEB)
    g_gameInstance = this;
    emscripten_set_main_loop(WebFrame, 0, 1); // 0 = 用瀏覽器更新頻率，1 = 模擬無限迴圈
#else
    while (!WindowShouldClose()) {
        Tick();
    }
#endif
}

void Game::Update() {
    int currentState = ui.GetMenuState();

    switch (currentState) {
        case 0: // 開始
            if (ui.IsStartButtonClicked()) {
                ui.SetMenuState(1); // 切換到角色選擇
            }
            break;

        case 1: // 角色選擇
            if (ui.IsWarriorSelected()) {
                StartNewBattle();   // 初始化戰鬥
                ui.SetMenuState(2); // 進入戰鬥畫面
            }
            break;

        case 2: // 戰鬥進行中
            if (battleManager != nullptr) {
                battleManager->Update();
                if (player != nullptr && player->HP <= 0) {
                    ui.SetMenuState(3); // 失敗
                }
                else if (battleManager->IsMonsterDead()){
                    if (battleManager->IsOnFinalLevel()) {
                        ui.SetMenuState(4); // 勝利
                    }
                    else {
                        battleManager->EnterRewardPhase();
                    }
                }
            }
            break;
        default:
            break;
    }
}

void Game::Draw() {
    // 先算出畫布在視窗中的位置與大小，用來裁切(scissor)出畫布範圍、其餘留黑邊。
    float scale = Screen::GetScale();
    int vpX = (int)((GetScreenWidth()  - Screen::VIRTUAL_WIDTH  * scale) * 0.5f);
    int vpY = (int)((GetScreenHeight() - Screen::VIRTUAL_HEIGHT * scale) * 0.5f);
    int vpW = (int)(Screen::VIRTUAL_WIDTH  * scale);
    int vpH = (int)(Screen::VIRTUAL_HEIGHT * scale);

    BeginDrawing();
    ClearBackground(BLACK); // 整個視窗先填黑 → 畫布以外就是黑邊

    BeginScissorMode(vpX, vpY, vpW, vpH); // 限制繪製只發生在畫布範圍內
    BeginMode2D(Screen::GetCamera());     // 套用「畫布座標→視窗」的縮放與置中

    ClearBackground(RAYWHITE);

    int currentState = ui.GetMenuState();

    switch (currentState) {
        case 0:
            ui.DrawStartMenu();
            break;
        case 1:
            ui.DrawCharacterSelect();
            break;
        case 2:
            if (battleManager != nullptr) {
                // 分派細像給battelMannger
                battleManager->Draw();
            }
            break;
        case 3:
            ui.DrawGameOverScreen();
            break;
        case 4:
            ui.DrawVictoryScreen();
            break;
    }

    EndMode2D();
    EndScissorMode();
    EndDrawing();
}
void Game::StartNewBattle() {
    if (battleManager != nullptr) {
        delete battleManager;
        battleManager = nullptr;
    }

    if (player == nullptr) {
        ClassType choice = ui.GetSelectedClass();
        switch (choice) {
            case ClassType::WARRIOR:
                player = new warrior();
                break;
            default:
                player = new warrior();
                break;
        }
        player->InitBasicDeck();
    } else {
        // 進入新戰鬥：HP 不變，重置護甲與狀態（多型，由各職業自行決定）
        player->ResetForNewBattle();
    }
    if (player->hand.empty()) {
        player->drawCard(5); 
    }

    //  初始化怪物
    if (currentMonster != nullptr) {
        delete currentMonster;
    }
    currentMonster = new monster();

    // 4. 正式開始戰鬥
    battleManager = new BattleManager(player, currentMonster, &ui);
}

void Game::Cleanup() {
    if (player != nullptr) {
        delete player;
        player = nullptr;
    }
    if (battleManager != nullptr) {
        delete battleManager;
        battleManager = nullptr;
    }
    
    ui.UnloadResources();
    CloseWindow();
}