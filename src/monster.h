#ifndef MONSTER_H
#define MONSTER_H
#include "Entity.h"
#include "Opponent.h"

enum class EpicBuffType{
    HONING,// 增加 BaseATK+2
    FERAL,// 增加 GrowATK+0.5
    BLOODLUST,// 造成傷害後回復 HP+3
    LACERATE,// 造成傷害後，玩家下回合抽牌 -1
    HEAVY_STUN,// 造成傷害後，25% 機率玩家下回合 coin -1
    THICK_HIDE,//DEF+5 
    HARDENING,// 單次受傷最高不超過 35
    PARRY,// 玩家 Combo=3 時，怪物 DEF+5
    TENACITY,// 最大 HP+30
    BARBS,// 玩家打出 A 卡時受到 1 傷害
    CHILL// 每回合第一個 Coin 內的 A 卡 ATK-1
};
// 一般地城怪物：繼承 Opponent，並擁有怪物專屬的「升級成長」與「Epic Buff」機制。
// （name / HP / maxHP / ATK / DEF / BaseATK / BaseDEF / isAlive 由 Opponent 基底提供）
class monster : public Opponent {
    public:
    float GrowATK=1.0;
    int GrowHP =15;

    bool hasBloodlust = false;
    bool hasLacerate = false;
    bool hasHeavyStun = false;
    bool hasHardening = false;
    bool hasParry = false;
    bool hasBarbs = false;
    bool hasChill = false;
    bool buffenemy = false;

    monster() {
        name = "Slime";
        HP = 5;
        maxHP = 5;
        BaseATK = 5;
    }

    void takeDamage(int damage) override;
    void upgradeFromNormalCard();
    void upgradeFromEpicCard();
    void upgradeFromLegendCard();
    void applyEpicBuff(EpicBuffType buffType);
    void ResetForNextTurn(Player* player) override;
    void ExecuteTurn(Player* player) override;

};
#endif
