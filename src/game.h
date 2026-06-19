#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "UI.h"
#include "BattleManager.h"
#include "Entity.h"
#include "monster.h"
class Game{//我是老闆
    UI ui;
    BattleManager* battleManager;

    Player* player;
    monster* currentMonster;

    const int screenWidth = 1280;
    const int screenHeight = 720;

public:
    Game();
    ~Game();
    void Init();//初始化
    void Run();//主迴圈
    void Cleanup();//清理
    void Tick();//跑一個影格 (Update + Draw)；網頁版由瀏覽器每幀呼叫
private:
    void Update();//監視  發送指令
    void Draw();//叫UI畫畫

    void StartNewBattle();//初始化BattleManager
};

#endif