#include "game.h"
#include <vector>
#include <cstdio>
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

void Game::Run() {//跑的過程
    while (!WindowShouldClose()) {
        Update(); // 處理邏輯、監視按鈕
        Draw();   // 繪製畫面
    }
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
    BeginDrawing();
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
        // 進入新戰鬥HP 不變，重置護甲和狀態
        player->DEF = 0; 
        player->BaseDEF = 0;
        warrior* w = dynamic_cast<warrior*>(player);
        if (w != nullptr) {
            w->Combo = 0;
            w->is_Fail_End_Turn = false;
        }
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