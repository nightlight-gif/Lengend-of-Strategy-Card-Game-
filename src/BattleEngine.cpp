#include "BattleEngine.h"
#include "Debug.h"
BattleEngine::BattleEngine(Player* p, Opponent* m) : player(p), currentMonster(m) {
}
void BattleEngine::ExecuteMonster(){
    currentMonster->ExecuteTurn(player);
}

void BattleEngine::EndPlayerTurn(){
    int damageToMonster = player->OnDealDamage(player->ATK, currentMonster);
    currentMonster->takeDamage(damageToMonster);
    DBG("[DEBUG] EndPlayerTurn: 玩家造成 " << damageToMonster << " 傷害, 怪物 HP=" << currentMonster->HP);

    if (currentMonster->isAlive) {
        DBG("[DEBUG] 怪物存活，執行回合前 ATK=" << currentMonster->ATK);
        currentMonster->ResetForNextTurn(player);
        DBG("[DEBUG] 怪物回合重置後 ATK=" << currentMonster->ATK);
        ExecuteMonster();
    }
    
    // 回合結束後的玩家專屬結算（餘裕 +HP、特殊勝利等）
    player->OnTurnEndResolve(currentMonster);

    player->ResetForNextTurn();
}
PlayResult BattleEngine::PlayCard(Card& card) {
    if (!player->PlayCardLogic(card)) {
        return PlayResult::FAILURE;
    }

    if (card.id != CardID::FAIL_END_TURN && player->shouldForceEndTurn()) {
        player->ClearForceEndTurn();
        DBG("[DEBUG] PlayCard: heavy punch effect forced end turn after non-A card. CardID=" << static_cast<int>(card.id));
        return PlayResult::FORCED_END_TURN;
    }

    return PlayResult::SUCCESS;
}