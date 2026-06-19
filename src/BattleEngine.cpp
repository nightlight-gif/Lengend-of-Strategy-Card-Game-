#include "BattleEngine.h"
#include <algorithm>
#include <iostream>
BattleEngine::BattleEngine(Player* p, monster* m) : player(p), currentMonster(m) {
}
void BattleEngine::ExecuteMonster(){
    currentMonster->ExecuteTurn(player);
}

void BattleEngine::EndPlayerTurn(){
    int damageToMonster = player->ATK;
    if(dynamic_cast<warrior*>(player) != nullptr){
        warrior* w = dynamic_cast<warrior*>(player);
        if(w->AIR_ATTACK){
            damageToMonster += 3*currentMonster->HP/10;
            w->AIR_ATTACK=false;
        }
        if(w->READY_TO_STRIKE){
            damageToMonster += damageToMonster/4;
            w->READY_TO_STRIKE=false;
        }
        if(w->RECOVER){
            player->HP += std::min(damageToMonster/2,10);
            w->RECOVER=false;
            if(player->HP > player->maxHP) player->HP = player->maxHP;
        }
        if(w->COMBO_CHANGE){
            w->DEF=0;
        }

    }
    currentMonster->takeDamage(damageToMonster);
    std::cout << "[DEBUG] EndPlayerTurn: 玩家造成 " << damageToMonster << " 傷害, 怪物 HP=" << currentMonster->HP << std::endl;
    
    if (currentMonster->isAlive) {
        std::cout << "[DEBUG] 怪物存活，執行回合前 ATK=" << currentMonster->ATK << std::endl;
        currentMonster->ResetForNextTurn(player);
        std::cout << "[DEBUG] 怪物回合重置後 ATK=" << currentMonster->ATK << std::endl;
        ExecuteMonster();
    }
    
    // 檢查餘裕。仍有硬幣，增加 +5 HP 和 +5 maxHP。檢查特殊勝利條件。玩家成功達成條件，則視為特殊勝利，增加攻擊力等於怪物剩餘 HP 的值。
    warrior* w = dynamic_cast<warrior*>(player);
    if (w != nullptr) {
        if(w->COIN_TO_HP_LIMIT && w->Coin > 0){
            w->HP += 5;
            w->maxHP += 5;
        }
        else if(w->WIN){
            w->ATK+=currentMonster->HP;
             std::cout << "[DEBUG] 特殊勝利條件達成，增加攻擊力 " << currentMonster->HP << " 點, 玩家 ATK=" << player->ATK << std::endl;
        }
        w->COIN_TO_HP_LIMIT = false;
        w->WIN = false;
    }

    player->ResetForNextTurn();
}
PlayResult BattleEngine::PlayCard(Card& card) {
    if (!player->PlayCardLogic(card)) {
        return PlayResult::FAILURE;
    }

    if (card.id != CardID::FAIL_END_TURN && player->shouldForceEndTurn()) {
        warrior* w = dynamic_cast<warrior*>(player);
        if (w != nullptr) {
            w->is_Fail_End_Turn = false;
        }
        std::cout << "[DEBUG] PlayCard: heavy punch effect forced end turn after non-A card. CardID=" << static_cast<int>(card.id) << "\n";
        return PlayResult::FORCED_END_TURN;
    }

    return PlayResult::SUCCESS;
}