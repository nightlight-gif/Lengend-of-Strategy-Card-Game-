#include "Entity.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <ctime>
void Player::drawCard(int amount){
    for(int i=0;i<amount;i++){
        if (hand.size() >= 5) break;
        if(deck.empty()){
            if(discardPile.empty())return;
            deck=discardPile;
            discardPile.clear();
            int n=deck.size();
            for(int j=n-1;j>0;j--){
                int k=rand()%(j+1);
                std::swap(deck[j],deck[k]);
            }

        }
        if(!deck.empty()){
            hand.push_back(deck.back());
            deck.pop_back();
        }
    }
}

void Player::takeDamage(int damage){
    if(damage>DEF)HP-=(damage-DEF);
    if(HP<0) HP=0;
}
warrior::warrior():Player(100){
    Combo=0;
    nextReq=Tag::None;
    Coin=2;
}
int warrior::getCoin(){
    return Coin;
}
void warrior::ComboReached(){
    if(Combo>0 && Combo%5==0){
        drawCard(1);
    }
}
bool warrior::PlayCardLogic(Card& card){

    if (!UseA && card.tag == Tag::A) {
        std::cout << "系統提示：絕對防禦狀態下，無法打出攻擊卡 (A 類)！" << std::endl;
        return false;
    }
    
    if(card.tag==Tag::B && !UseB){
        std::cout << "目前無法使用B牌！" << std::endl;
        return false;
    }
    if(Combo==0){
        if(this->Coin>0){
            this->Coin --;
            Combo=1;
            if(!FATE)this->ATK+=card.atk;
            else this->ATK+=card.atk*2;
            this->DEF+=card.def;
            ExecuteEffect(card.effect);
            if(card.effect==CardEffect::START_DRAW)drawCard(1);
            playCardCount++;
            nextReq=card.nextReq;
            pendingComboEffect=card.effect;
        }
        else{
            std::cout << "無硬幣且不在連擊狀態，無法出牌！" << std::endl;
            return false;
        }
    }
    else{
        if(!FATE)this->ATK+=card.atk;
        else this->ATK+=card.atk*2;
        this->DEF+=card.def;
        ExecuteEffect(card.effect);
        playCardCount++;
        if(card.tag==nextReq || nextReq==Tag::Any || card.tag==Tag::Any || LEGENDARY_COMBO){
            if(is_Fail_End_Turn){
                is_Fail_End_Turn = false;
            }
            Combo++;
            ComboReached();
            nextReq=card.nextReq;
            ExecuteCombo(pendingComboEffect);

        }
        else{
            if(is_Fail_End_Turn){
                is_Fail_End_Turn = false;
                Coin=0;
            }
            EndCombo();
        }
        pendingComboEffect=card.effect;
    }

    return true;
}
void warrior::EndCombo(){
    Combo=0;
    nextReq=Tag::None;
    this->UseB=true;
    is_Fail_End_Turn=false;
    FATE=false;
}
void warrior::ExecuteEffect(CardEffect target){
    switch(target){
        case CardEffect::FAIL_END_TURN:
            is_Fail_End_Turn = true;
            break;
        case CardEffect::RECOVER_COIN_IF_COMBO_0:
            if(Combo==1) Coin++;
            break;
        case CardEffect::COIN_TO_HP_LIMIT:
            // 只標記效果，在回合結束時檢查硬幣
            {
                warrior* w = dynamic_cast<warrior*>(this);
                if (w != nullptr) {
                    w->COIN_TO_HP_LIMIT = true;
                    std::cout << "[DEBUG] COIN_TO_HP_LIMIT: 標記效果，將在回合結束時檢查硬幣" << std::endl;
                }
            }
            break;
        case CardEffect::LOCK_B_CARD:
            HP-=2;
            UseB=false;
            //實作只能使用A牌的邏輯(不能用B牌)
            break;
        case CardEffect::LOCK_A_CARD:
            UseA=false;
            //實作只能使用B牌的邏輯(不能用A牌)
            break;
        case CardEffect::MONSTER_BUFF_DRAW:
            //實作怪物增強並抽牌的邏輯
            Buffenemy=true;
            drawCard(1);
            break;
        case CardEffect::RANDOM_DEF:
            DEF+=rand()%9; //隨機增加0-8點防禦
            break;
        case CardEffect::ODD_EVEN_BUFF:
            if(Combo%2==0) DEF+=3; //偶數連擊增加防禦
            else ATK+=3; //奇數連擊增加攻擊
            break;
        //史詩卡
        case CardEffect::COMBO_COIN:
            if(Combo>=6) ComboCoin=true;
            break;
        case CardEffect::RECOVER:
            RECOVER=true;
            break;
        case CardEffect::AIR_ATTACK:
            AIR_ATTACK=true;
            break;
        case CardEffect::COMBO_ATK:
            ATK+=Combo*2;
            break;
        case CardEffect::SHIELD_BASH:
            ATK+=DEF;
            break;

        //傳說卡
        case CardEffect::DEF_DELAY:
            DEF_DELAY=true;
            break;
        case CardEffect::FATE:
            Coin=maxCoin;
            FATE=true;
            break;
        case CardEffect::COMBO_CHANGE:
            COMBO_CHANGE=true;
            ComboReachRequirement=2;
            break;
        case CardEffect::FAIR_TRADE:
        {
            int temp=ATK;
            ATK=HP;
            HP=temp;
            EndCombo();
            break;
        }
        case CardEffect::LEGENDARY_COMBO:
            LEGENDARY_COMBO=true;
            maxCoin=1;
            break;
        case CardEffect::LAST_STAND:
            ATK+=playCardCount*3;
            break;


    }
}
void warrior::ExecuteCombo(CardEffect target){
    switch(target){
        case CardEffect::RANDOM_DEF:
            DEF-=3;
            break;
        case CardEffect::END_COMBO_DRAW:
            drawCard(1);
            EndCombo();
            break;
        case CardEffect::PERMANENT_BUFF_DEF:
            BaseDEF+=1;
            break;
        case CardEffect::MONSTER_BUFF_DRAW:
            drawCard(1);
            break;
        case CardEffect::DRAW_IF_NO_A:
        {
            bool hasA=false;
            for(const Card& c:hand){
                if(c.tag==Tag::A){
                    hasA=true;
                    break;
                }
            }
            if(!hasA) drawCard(1);
        }
        case CardEffect::LOCK_B_CARD:
            ATK+=3;
            break;
        case CardEffect::EXPLODE:
            ATK+5;
            break;
        case CardEffect::CRAZY_DRAW:
            drawCard(5);
            break;
        case CardEffect::SHIELD_WALL:
            DEF+=DEF;
            break;
        case CardEffect::SHIELD_BASH:
            ATK+=1;
            break;
        case CardEffect::DETECT:
            BaseATK+=1;
            break;
        case CardEffect::IRON_WIND:
            DEF+=4;
            ATK+=4;
            break;
        case CardEffect::READY_TO_STRIKE:
            READY_TO_STRIKE=true;
            break;
        case CardEffect::DEF_DELAY:
            ATK+=1;
            break;
        case CardEffect::COMBO_BUFF_ATK:
            ATK+=Combo;
            EndCombo();
            break;

    }
}
void Player::ResetForNextTurn(){
    ATK=BaseATK;
    discardHand();
    drawCard(5);
}
void warrior::ResetForNextTurn(){
    Player::ResetForNextTurn();
     if(DEF_DELAY){
        DEF_DELAY=false;
    }
    else DEF=BaseDEF;
    EndCombo();
    pendingComboEffect = CardEffect::None;
    Coin=maxCoin;
    if(ComboCoin) {
        Coin++;
        ComboCoin=false;}
    Combo=0;
    is_Fail_End_Turn = false;
    COIN_TO_HP_LIMIT = false;
}
void Player::discardHand(){
    while(!hand.empty()){
        discardPile.push_back(hand.back());
        hand.pop_back();
    }
    hand.clear();
}


void Player::ShuffleDeck() {
    if (deck.empty()) return;
    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(deck.begin(), deck.end(), g);
}
void warrior::InitBasicDeck(){
    deck.clear();
    deck.push_back(CardDatabase::getCard(CardID::START_DRAW));
    deck.push_back(CardDatabase::getCard(CardID::LOCK_B_CARD));
    deck.push_back(CardDatabase::getCard(CardID::END_COMBO_DRAW));
    deck.push_back(CardDatabase::getCard(CardID::FAIL_END_TURN));
    deck.push_back(CardDatabase::getCard(CardID::MONSTER_BUFF_DRAW));
    deck.push_back(CardDatabase::getCard(CardID::RANDOM_DEF));
    deck.push_back(CardDatabase::getCard(CardID::RANDOM_DEF));
    deck.push_back(CardDatabase::getCard(CardID::RANDOM_DEF));
    deck.push_back(CardDatabase::getCard(CardID::PERMANENT_BUFF_DEF));
    deck.push_back(CardDatabase::getCard(CardID::END_COMBO_DRAW));

    ShuffleDeck();
}

std::string warrior::getNextRequirement(){
    switch(nextReq){
        case Tag::None:
            return "None";
        case Tag::A:
            return "A";
        case Tag::B:
            return "B";
        case Tag::Any:
            return "Any";
    }
    return "None";
}

void Player::InitStates(){
    for(size_t i=0;i<burnPile.size();i++){
        deck.push_back(burnPile.back());
        burnPile.pop_back();
    }
    burnPile.clear();
    if(dynamic_cast<warrior*>(this) != nullptr){
        warrior* w = dynamic_cast<warrior*>(this);
        w->Combo=0;
        w->nextReq=Tag::None;
        w->maxCoin=2;
        w->UseB=true;
        w->UseA=true;
        w->is_Fail_End_Turn=false;
        w->ComboCoin=false;
        w->RECOVER=false;
        w->Buffenemy=false;
        w->AIR_ATTACK=false;
        w->READY_TO_STRIKE=false;
        w->playCardCount=0;
        w->DEF_DELAY=false;
        w->FATE=false;
        w->COMBO_CHANGE=false;
        w->FAIR_TRADE=false;
        w->LEGENDARY_COMBO=false;
        //w->atk=0;
        w->DEF=0;
        w->BaseDEF=0;

    }
}