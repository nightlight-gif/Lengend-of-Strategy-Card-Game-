#ifndef BATTLE_ENGINE_H
#define BATTLE_ENGINE_H

#include "Entity.h"
#include "Opponent.h"
#include "Card.h"

enum class PlayResult {
    SUCCESS,
    FORCED_END_TURN,
    FAILURE
};

class BattleEngine {
private:
    Player* player;
    Opponent* currentMonster;
    void ExecuteMonster();

public:
    BattleEngine(Player* p, Opponent* m);
    ~BattleEngine() = default;

    PlayResult PlayCard(Card& card);
    void EndPlayerTurn();
};

#endif