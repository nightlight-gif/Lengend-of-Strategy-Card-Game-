#ifndef ENTITY_H
#define ENTITY_H

#include<vector>
#include<string>
#include "CardDatabase.h"
#include "Card.h"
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
    void InitStates();
    void discardHand();    
    bool removeCardFromDeck(CardID id);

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
    std::string getNextRequirement();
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


