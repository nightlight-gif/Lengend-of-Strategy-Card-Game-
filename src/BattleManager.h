#ifndef BATTLEMANAGER_H
#define BATTLEMANAGER_H

#include <vector>
#include "Entity.h"
#include "monster.h"
#include "BattleEngine.h"
#include "UI.h"

enum class BattleState {
    PLAYER_TURN,        
    MONSTER_TURN,       
    REWARD_CARD_SELECT, 
    REWARD_BUFF_SELECT, 
    NEXT_LEVEL_INIT,    
    GAME_OVER
};

class BattleManager {
    Player* player;
    monster* currentMonster;
    UI* ui;
    BattleEngine* engine;
    int currentLevel;
    const int MAX_LEVEL = 11;
    BattleState currentState;

    std::vector<Card> cardChoices;         
    std::vector<EpicBuffType> buffChoices;
    std::vector<Card> epicBuffChoices;
    std::vector<Card> legendCardChoices;

    void ProcessPlayerTurn();
    void ProcessMonsterTurn();
    void ProcessCardSelectPhase();
    void ProcessBuffSelectPhase();
    void InitNextLevel();

    void GenerateCardChoices();
    void GenerateEpicBuffChoices();
    void GenerateLegendCardChoices();

    // 關卡里程碑（集中管理，避免魔法數字散落各處）
    static bool IsEpicRewardLevel(int level)    { return level == 3 || level == 8; }   // 發放史詩卡獎勵
    static bool IsLegendRewardLevel(int level)  { return level == 5 || level == 10; }  // 發放傳說卡獎勵
    static bool IsEpicMonsterLevel(int level)   { return level == 4 || level == 9; }   // 怪物史詩升級
    static bool IsLegendMonsterLevel(int level) { return level == 6 || level == 11; }  // 怪物傳說升級

public:
    BattleManager(Player* p, monster* m,UI* u);
    ~BattleManager();
    void Update(); 
    void Draw();
    int GetCurrentLevel() const { return currentLevel; }
    bool IsOnFinalLevel() const { return currentLevel == MAX_LEVEL; } // 是否在最終關（破關判定用）
    void EnterRewardPhase();
    bool IsMonsterDead() const;
};
#endif

//改UI出牌問題