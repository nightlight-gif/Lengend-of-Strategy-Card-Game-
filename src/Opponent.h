#ifndef OPPONENT_H
#define OPPONENT_H
#include <string>

class Player; // 只用到指標，前向宣告即可

// 戰鬥對手的抽象基底。
// 普通怪物 monster 與未來的鬼影 GhostOpponent 都繼承它，
// 讓 BattleEngine 能用同一套介面對待任何對手（多型）。
class Opponent {
public:
    std::string name = "Enemy";
    int HP = 5;
    int maxHP = 5;
    int ATK = 0;
    int DEF = 0;
    int BaseATK = 0;
    int BaseDEF = 0;
    bool isAlive = true;

    virtual ~Opponent() = default;

    virtual void takeDamage(int damage) = 0;            // 承受玩家傷害
    virtual void ResetForNextTurn(Player* player) = 0;  // 回合開始前重置
    virtual void ExecuteTurn(Player* player) = 0;       // 對玩家行動（攻擊）
};

#endif
