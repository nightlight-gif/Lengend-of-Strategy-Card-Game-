#include "BattleManager.h"
#include <cstdlib>
#include <iostream>
void BattleManager::ProcessPlayerTurn(){
    if(!currentMonster->isAlive){
        return;
    }
    if(ui->IsEndTurnButtonClicked()){
        engine->EndPlayerTurn();
        currentState=BattleState::MONSTER_TURN;
        return;
    }
    int clickedIndex = ui->GetClickedCardIndex(player->hand, false);
    if(clickedIndex != -1){
        Card selectedCard = player->hand[clickedIndex];
        player->hand.erase(player->hand.begin() + clickedIndex); // 先從手牌移除，讓 drawCard 正常運作

        PlayResult result = engine->PlayCard(selectedCard);
        if (result == PlayResult::SUCCESS) {
            player->discardPile.push_back(selectedCard);
        }
        else if (result == PlayResult::FORCED_END_TURN) {
            player->discardPile.push_back(selectedCard);
            engine->EndPlayerTurn();
            currentState = BattleState::MONSTER_TURN;
            return;
        }
        else {
            // 出牌失敗時恢復手牌
            player->hand.insert(player->hand.begin() + clickedIndex, selectedCard);
        }
    }
}
void BattleManager::ProcessMonsterTurn(){
    if(player->HP <= 0){
        currentState=BattleState::GAME_OVER;
        return;
    }
    else if(!currentMonster->isAlive){
        std::cout << "[DEBUG] Monster dead at level=" << currentLevel << ", entering reward phase." << std::endl;
        player->BaseDEF=0;
        EnterRewardPhase();
        return;
    }
    else{
        currentState=BattleState::PLAYER_TURN;
    }

}
void BattleManager::ProcessCardSelectPhase(){
    int clickedIndex = ui->GetClickedCardIndex(cardChoices,true);
    if(clickedIndex != -1){
        Card& selectedCard = cardChoices[clickedIndex];
        player->deck.push_back(selectedCard);
        cardChoices.clear();
        std::cout << "[DEBUG] Player selected normal reward card id=" << static_cast<int>(selectedCard.id) << " at level=" << currentLevel << std::endl;
        currentState=BattleState::NEXT_LEVEL_INIT;
    }
}
void BattleManager::ProcessBuffSelectPhase(){
    // 處理史詩或傳說獎勵的選擇
    int clickedIndex = -1;
    if (currentLevel == 3 || currentLevel == 8) {
        clickedIndex = ui->GetClickedCardIndex(epicBuffChoices, true);
        if (clickedIndex != -1) {
            Card& selected = epicBuffChoices[clickedIndex];
            player->deck.push_back(selected);
            epicBuffChoices.clear();
            // 選完獎勵後進入下一關初始化
            currentState = BattleState::NEXT_LEVEL_INIT;
            return;
        }
    } else if (currentLevel == 5 || currentLevel == 10) {
        clickedIndex = ui->GetClickedCardIndex(legendCardChoices, true);
        if (clickedIndex != -1) {
            Card& selected = legendCardChoices[clickedIndex];
            player->deck.push_back(selected);
            legendCardChoices.clear();
            currentState = BattleState::NEXT_LEVEL_INIT;
            return;
        }
    } else {
        // 非預期狀態，直接進入下一關
        currentState = BattleState::NEXT_LEVEL_INIT;
    }
}
void BattleManager::InitNextLevel(){
    currentLevel++;
    player->InitStates();

    if(currentLevel>MAX_LEVEL){
        currentState=BattleState::GAME_OVER;
        return;
    }
    
    // 調試輸出：升級前
    std::cout << "\n=== InitNextLevel 開始 ===" << std::endl;
    std::cout << "關卡: " << (currentLevel - 1) << " -> " << currentLevel << std::endl;
    std::cout << "[升級前] BaseATK=" << currentMonster->BaseATK << ", ATK=" << currentMonster->ATK 
              << ", GrowATK=" << currentMonster->GrowATK << std::endl;
    
    // 根據 currentLevel 初始化新的怪物
    if(currentLevel == 6 || currentLevel == 11) {
        currentMonster->upgradeFromLegendCard();
    }
    else if(currentLevel == 4 || currentLevel == 9){
        currentMonster->upgradeFromEpicCard();
    }
    else currentMonster->upgradeFromNormalCard();
    
    // 調試輸出：升級後
    std::cout << "[升級後] BaseATK=" << currentMonster->BaseATK << ", ATK=" << currentMonster->ATK 
              << ", GrowATK=" << currentMonster->GrowATK << std::endl;

    player->ResetForNextTurn();

    std::cout << "=== 下一關開始 ===" << std::endl;
    std::cout << "當前關卡: " << currentLevel << std::endl;
    std::cout << "怪物 BaseATK=" << currentMonster->BaseATK << ", ATK=" << currentMonster->ATK << std::endl;
    std::cout << "手牌數: " << player->hand.size() << std::endl;
    std::cout << "牌庫數: " << player->deck.size() << std::endl;

    currentState=BattleState::PLAYER_TURN;
}

void BattleManager::GenerateCardChoices(){
    cardChoices.clear();
    // 普通卡池：原有 0-12 + 新卡 30, 31, 32, 33, 36
    std::vector<int> normalCardPool = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 30, 31, 32, 33, 36};
    //0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12
    int poolSize = normalCardPool.size();
    
    while (cardChoices.size() < 3) {
        int randomPoolIndex = rand() % poolSize;
        int randomIndex = normalCardPool[randomPoolIndex];
        Card newCard = CardDatabase::getCard(static_cast<CardID>(randomIndex));
        
        // 檢查是否已經存在相同的卡牌
        bool isDuplicate = false;
        for (const auto& existingCard : cardChoices) {
            if (existingCard.id == newCard.id) {
                isDuplicate = true;
                break;
            }
        }
        
        if (!isDuplicate) {
            cardChoices.push_back(newCard);
        }
    }
}

void BattleManager::GenerateEpicBuffChoices(){
    epicBuffChoices.clear();

    // 史詩卡池：原有 13-23 + 新卡 37, 38, 39, 40
    std::vector<int> epicCardPool = {13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 37, 38, 39, 40};
    int poolSize = epicCardPool.size();

    while (epicBuffChoices.size() < 3) {
        
        int randomPoolIndex = rand() % poolSize;
        int randomIndex = epicCardPool[randomPoolIndex];
        Card newEpicCard = CardDatabase::getCard(static_cast<CardID>(randomIndex));
        
        // 檢查是否已經存在相同的卡牌
        bool isDuplicate = false;
        for (const auto& existingCard : epicBuffChoices) {
            if (existingCard.id == newEpicCard.id) {
                isDuplicate = true;
                break;
            }
        }
        
        if (!isDuplicate) {
            epicBuffChoices.push_back(newEpicCard);
        }
    }
}

void BattleManager::GenerateLegendCardChoices(){
    legendCardChoices.clear();

    int minLegendIndex = 24; 
    int maxLegendIndex = 29; 
    int poolSize = (maxLegendIndex - minLegendIndex) + 1;


    while (legendCardChoices.size() < 3) {
        
        int randomIndex = minLegendIndex + (rand() % poolSize);
        Card newLegendCard = CardDatabase::getCard(static_cast<CardID>(randomIndex));
        
        // 檢查是否已經存在相同的卡牌
        bool isDuplicate = false;
        for (const auto& existingCard : legendCardChoices) {
            if (existingCard.id == newLegendCard.id) {
                isDuplicate = true;
                break;
            }
        }
        
        if (!isDuplicate) {
            legendCardChoices.push_back(newLegendCard);
        }
    }
}

BattleManager::BattleManager(Player* p, monster* m,UI* u):
    player(p), currentMonster(m), ui(u), currentLevel(1), currentState(BattleState::PLAYER_TURN) {
        engine = new BattleEngine(player, currentMonster);
    }
BattleManager::~BattleManager(){
    delete engine;
}
void BattleManager::Update(){
    switch(currentState){
        case BattleState::PLAYER_TURN:
            ProcessPlayerTurn();
            break;
        case BattleState::MONSTER_TURN:
            ProcessMonsterTurn();
            break;
        case BattleState::REWARD_CARD_SELECT:
            ProcessCardSelectPhase();
            break;
        case BattleState::REWARD_BUFF_SELECT:
            ProcessBuffSelectPhase();
            break;
        case BattleState::NEXT_LEVEL_INIT:
            InitNextLevel();
            break;
        case BattleState::GAME_OVER:
            break;
    }
}
void BattleManager::Draw(){
    ui->DrawBattleState(player, currentMonster, currentLevel);
    //DrawText(TextFormat("DEBUG Hand Size: %d", (int)player->hand.size()), 10, 10, 20, YELLOW);
    //DrawText(TextFormat("DEBUG Deck Size: %d", (int)player->deck.size()), 10, 40, 20, YELLOW);
    switch(currentState){
        case BattleState::PLAYER_TURN:
            ui->DrawPlayerHand(player->hand);
            break;
        case BattleState::REWARD_CARD_SELECT:
            ui->DrawCardChoices(cardChoices);
            break;
        case BattleState::REWARD_BUFF_SELECT:
            // 根據當前關卡顯示對應的獎勵選項
            if (currentLevel == 3 || currentLevel == 8) {
                ui->DrawCardChoices(epicBuffChoices);
            } else if (currentLevel == 5 || currentLevel == 10) {
                ui->DrawCardChoices(legendCardChoices);
            }
            break;
        case BattleState::GAME_OVER:
            if(player->HP<=0) ui->DrawGameOverScreen();
            else ui->DrawVictoryScreen();
            break;
        default:
            break;
    }
    
}

void BattleManager::EnterRewardPhase() {
    if (!(currentState == BattleState::PLAYER_TURN || currentState == BattleState::MONSTER_TURN)) {
        return;
    }

    cardChoices.clear();
    epicBuffChoices.clear();
    legendCardChoices.clear();

    if(currentLevel == 3 || currentLevel == 8) {
        std::cout << "[DEBUG] EnterRewardPhase: generating epic reward choices for level=" << currentLevel << std::endl;
        GenerateEpicBuffChoices();
        currentState = BattleState::REWARD_BUFF_SELECT;
    } else if(currentLevel == 5 || currentLevel == 10) {
        std::cout << "[DEBUG] EnterRewardPhase: generating legend reward choices for level=" << currentLevel << std::endl;
        GenerateLegendCardChoices();
        currentState = BattleState::REWARD_BUFF_SELECT;
    } else {
        std::cout << "[DEBUG] EnterRewardPhase: generating normal reward choices for level=" << currentLevel << std::endl;
        GenerateCardChoices();
        currentState = BattleState::REWARD_CARD_SELECT;
    }
}

bool BattleManager::IsMonsterDead() const {
    if (currentState == BattleState::PLAYER_TURN || currentState == BattleState::MONSTER_TURN) {
        return currentMonster != nullptr && currentMonster->HP <= 0;
    }
    return false;
}