#ifndef ENTITY_H
#define ENTITY_H

#include<vector>
#include<string>
#include "CardDatabase.h"
#include "Card.h"

class Opponent; // 只用到指標，前向宣告即可

enum class ClassType {
    NONE = -1,
    WARRIOR = 0,
    MAGE = 1,
    ROGUE = 2
};

class Player{
    public:
    Player(int hp) : HP(hp), maxHP(hp), ATK(0), DEF(0), BaseDEF(0), BaseATK(0) {}
    virtual ~Player() = default;
    virtual void ExecuteEffect(CardEffect target) = 0; 
    virtual void ExecuteCombo(CardEffect target, Tag cardTag) = 0;
    void ShuffleDeck();

    int HP;
    int maxHP;
    int ATK=0;
    int DEF=0;
    int BaseDEF=0;
    int BaseATK=0;
    int Newmoon=0;
    int Broken=0;
    int BLOOD=0;
    int MaxHandSize=5;
    std::vector<Card> deck;
    std::vector<Card> hand;
    std::vector<Card> discardPile;
    std::vector<Card> burnPile;
    void drawCard(int amount);
    void burnCard(const Card& card) {
        burnPile.push_back(card);
    }
    void takeDamage(int damage);
    virtual bool PlayCardLogic(Card& card)=0;
    virtual bool shouldForceEndTurn() { return false; }
    virtual void ResetForNextTurn();
    virtual void InitBasicDeck()=0;
    virtual void InitStates();
    void discardHand();
    bool removeCardFromDeck(CardID id);

    // ===== 玩家專屬掛勾（預設不做事；warrior 覆寫，讓呼叫端免去向下轉型 downcast）=====
    virtual int  OnDealDamage(int baseDamage, Opponent* /*target*/) { return baseDamage; } // 結算打出傷害前的專屬效果
    virtual void OnTurnEndResolve(Opponent* /*target*/) {}      // 回合結束後（怪物已反擊）的專屬結算
    virtual void ClearForceEndTurn() {}                         // 清除「強制結束回合」狀態
    virtual void ResetForNewBattle() { DEF = 0; BaseDEF = 0; }  // 進入新一場戰鬥的重置
    // 顯示用：UI 透過這些查詢，不需 downcast
    virtual bool HasComboSystem() const { return false; }
    virtual int  GetCoinDisplay() const { return 0; }
    virtual int  GetComboDisplay() const { return 0; }
    virtual std::string GetNextReqDisplay() const { return "None"; }

};

class warrior:public Player{
    public:
    int Combo=0;
    int playCardCount=0;
    
    warrior();
    int getCoin();
    void ComboReached();
    bool PlayCardLogic(Card& card) override;
    void ResetForNextTurn() override;
    void InitStates() override;
    int  OnDealDamage(int baseDamage, Opponent* target) override;
    void OnTurnEndResolve(Opponent* target) override;
    void ClearForceEndTurn() override { is_Fail_End_Turn = false; }
    void ResetForNewBattle() override;
    bool HasComboSystem() const override { return true; }
    int  GetCoinDisplay() const override { return Coin; }
    int  GetComboDisplay() const override { return Combo; }
    std::string GetNextReqDisplay() const override { return getNextRequirement(); }
    Tag nextReq=Tag::None;
    CardEffect pendingComboEffect = CardEffect::None;
    void ExecuteEffect(CardEffect targetEffect);
    void ExecuteCombo(CardEffect targetEffect, Tag cardTag) override;
    bool is_Fail_End_Turn=false;
    void loseCoin(int amount) {
        Coin -= amount;
        if (Coin < 0) Coin = 0;
    }
    
    void EndCombo();
    bool shouldForceEndTurn() override { return is_Fail_End_Turn; }

    bool ComboCoin = false;
    bool RECOVER = false;
    bool Buffenemy = false;
    bool AIR_ATTACK = false;
    bool READY_TO_STRIKE = false;
    bool DEF_DELAY = false;
    bool FATE = false;
    bool COMBO_CHANGE = false;
    bool FAIR_TRADE = false;
    bool LEGENDARY_COMBO = false;
    bool COIN_TO_HP_LIMIT = false;
    bool UseA=true;
    bool WIN=false;

    int ComboReachRequirement=5;
    
    int getCombo(){return Combo;}
    int getHandCardCount(){return hand.size();}
    std::string getNextRequirement() const;
    int Coin = 2;
    int maxCoin=2;
    int TRAINING=0;
    bool UseB=true;
    int WIN_VALUE=2*3*5*7;
    int LUCKY=0;


    private:
    void InitBasicDeck();
   
    

    
};
#endif


