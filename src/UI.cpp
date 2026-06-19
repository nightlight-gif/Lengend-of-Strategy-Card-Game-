#include "UI.h"
#include "Screen.h"
#include <string>
UI::UI():currentMenuState(0) {}
UI::~UI() {
    UnloadResources();
}
void UI::LoadResources(){
    
    for(int i = 0; i <= 40; ++i){
        CardID id = static_cast<CardID>(i);
        std::string fullPath = texturePath + std::to_string(i) + ".png";

        cardTextures[id] = LoadTexture(fullPath.c_str());
        
        if (cardTextures[id].id == 0) {
            TraceLog(LOG_ERROR, "Failed to load card texture: %s", fullPath.c_str());
        } else {
            // 套用過濾器。不知道是啥但會提升畫質
            GenTextureMipmaps(&cardTextures[id]);
            SetTextureFilter(cardTextures[id], TEXTURE_FILTER_TRILINEAR);
        }
    }//i<卡數
    
    warriorTexture = LoadTexture("resources/warrior.png");

    backgroundTexture = LoadTexture("resources/battle_bg.png");

    monsterTexture = LoadTexture("resources/monster.png");
}
void UI::UnloadResources() {
    for (auto& pair : cardTextures) {
        UnloadTexture(pair.second);
    }
    cardTextures.clear();
    UnloadTexture(warriorTexture);
    UnloadTexture(backgroundTexture);
    UnloadTexture(monsterTexture);
}
void UI::DrawStartMenu(){
    ClearBackground(BLACK);
    DrawText("DUNGEON CARD BATTLE", 350, 200, 50, RAYWHITE);

    Rectangle startBtn = { 540, 400, 200, 60 };
    DrawRectangleRec(startBtn, MAROON);
    DrawText("START GAME", 570, 420, 20, RAYWHITE);
    if (CheckCollisionPointRec(Screen::GetVirtualMouse(), startBtn)) {
        DrawRectangleLinesEx(startBtn, 3, GOLD);
    }
}

void UI::DrawCharacterSelect(){
    ClearBackground(DARKGRAY);
    DrawText("SELECT YOUR CHARACTER", 400, 100, 30, RAYWHITE);

    Rectangle warriorBox = { 540, 200, 200, 350 };
    DrawRectangleRec(warriorBox, GRAY);
    
    // 繪製戰士圖：用「目標顯示寬度」換算縮放，素材換任何解析度顯示大小都不變
    const float warriorW = 252.0f; // = 舊 2100*0.12
    float wScale = warriorW / (float)warriorTexture.width;
    Vector2 warriorPos = { 515, 170 };
    DrawTextureEx(warriorTexture, warriorPos, 0.0f, wScale, WHITE);
    
    DrawText("WARRIOR", 595, 480, 20, GOLD);

    if (CheckCollisionPointRec(Screen::GetVirtualMouse(), warriorBox)) {
        DrawRectangleLinesEx(warriorBox, 4, SKYBLUE);
    }
}
void UI::DrawBattleState(Player* p, monster* m, int level){
    DrawTexture(backgroundTexture, 0, 0, WHITE);
    // 關卡資訊
    DrawText(TextFormat("LEVEL: %d", level), 20, 20, 25, YELLOW);

    // 玩家狀態 (左下)
    DrawRectangle(50, 620, 300, 25, BLACK);
    DrawRectangle(50, 620, (int)(300 * ((float)p->HP / p->maxHP)), 25, GREEN);
    DrawText(TextFormat("HP: %d/%d", p->HP, p->maxHP), 60, 625, 18, WHITE);
    DrawText(TextFormat("DEF: %d", p->DEF), 50, 590, 20, SKYBLUE);
    DrawText(TextFormat("ATK: %d",p->ATK),50, 545, 20, RED);
    if(p->HasComboSystem()) {
        DrawText(TextFormat("COIN: %d", p->GetCoinDisplay()), 50, 500, 20, GOLD);
        DrawText(TextFormat("COMBO: %d", p->GetComboDisplay()), 50, 455, 20, GOLD);
        DrawText(TextFormat("NEXT: %s", p->GetNextReqDisplay().c_str()), 50, 410, 20, GOLD);
    }
    // 怪物狀態 (右上)
    DrawRectangle(930, 80, 300, 25, BLACK);
    DrawRectangle(930, 80, (int)(300 * ((float)m->HP / m->maxHP)), 25, RED);
    DrawText(TextFormat("%s HP: %d/%d", m->name.c_str(), m->HP, m->maxHP), 940, 85, 18, WHITE);
    DrawText(TextFormat("ATK: %d", m->ATK), 930, 50, 20, RED);

    Vector2 monsterPos = { 950.0f, 130.0f };
    DrawTextureEx(monsterTexture, monsterPos, 0.0f, 0.3f, WHITE);


    // 結束回合按鈕
    Rectangle endTurnBtn = { 1100, 620, 150, 50 };
    DrawRectangleRec(endTurnBtn, DARKBLUE);
    DrawText("END TURN", 1130, 635, 18, WHITE);
    if (CheckCollisionPointRec(Screen::GetVirtualMouse(), endTurnBtn)) DrawRectangleLinesEx(endTurnBtn, 2, WHITE);
}

void UI::DrawPlayerHand(const std::vector<Card>& hand) {
    if (hand.empty()) return; // 沒手牌就不畫

    // 以「畫布像素的目標寬度」決定卡牌大小，再由各貼圖實際解析度換算縮放，
    // 這樣素材換任何解析度都不影響顯示大小與點擊範圍。
    const float aspect  = 1408.0f / 1056.0f; // 卡牌高/寬（縮圖後比例不變）
    const float normalW = 190.0f;            // 一般手牌寬度（= 舊 1056*0.18）
    const float hoverW  = 253.0f;            // 指到放大寬度（= 舊 1056*0.24）
    const float spacing = 228.0f;            // 間距(包含0.2張牌的空隙)
    const float normalH = normalW * aspect;

    float totalWidth = ((hand.size() - 1) * spacing) + normalW;
    float startX = (Screen::VIRTUAL_WIDTH - totalWidth) / 2.0f;
    float startY = 480.0f;

    int hoveredIndex = -1;
    Vector2 mousePos = Screen::GetVirtualMouse();

    // 碰撞判定
    for (int i = (int)hand.size() - 1; i >= 0; i--) {
        float cardX = startX + i * spacing;
        Rectangle cardRect = { cardX, startY, normalW, normalH };
        if (CheckCollisionPointRec(mousePos, cardRect)) {
            hoveredIndex = i;
            break; // 到最上層被指到的牌停止
        }
    }

    // 畫一般牌（半透明）
    for (int i = 0; i < (int)hand.size(); i++) {
        if (i == hoveredIndex) continue; // 跳過被指到的那張
        if (!cardTextures.count(hand[i].id)) continue;
        Texture2D tex = cardTextures[hand[i].id];
        float scale = normalW / (float)tex.width; // 由實際貼圖尺寸換算
        Vector2 pos = { startX + i * spacing, startY };
        DrawTextureEx(tex, pos, 0.0f, scale, Fade(WHITE, 0.6f));
    }

    // 畫指到的牌（放大、底部對齊原位）
    if (hoveredIndex != -1 && cardTextures.count(hand[hoveredIndex].id)) {
        Texture2D tex = cardTextures[hand[hoveredIndex].id];
        float scale  = hoverW / (float)tex.width;
        float hoverH = hoverW * aspect;
        Vector2 popPos = {
            startX + hoveredIndex * spacing - ((hoverW - normalW) / 2.0f),
            startY - (hoverH - normalH)
        };
        DrawTextureEx(tex, popPos, 0.0f, scale, WHITE);
    }
}
void UI::DrawCardChoices(const std::vector<Card>& choices){
    DrawRectangle(0, 0, Screen::VIRTUAL_WIDTH, Screen::VIRTUAL_HEIGHT, Fade(BLACK, 0.6f));
    DrawText("CHOOSE A NEW CARD", 480, 180, 30, GOLD);

    const float cardWidth = 264.0f;          // 獎勵卡寬度（= 舊 1056*0.25）
    const float spacing = cardWidth * 1.2f;  // 卡牌寬度 + 0.2倍空隙

    float totalWidth = (choices.size() - 1) * spacing + cardWidth;
    float startX = Screen::VIRTUAL_WIDTH / 2.0f - totalWidth / 2.0f;

    for (int i = 0; i < (int)choices.size(); i++) {
        // 獎勵選牌放在畫面中央
        Vector2 pos = { startX + i * spacing, 250.0f };
        if (cardTextures.count(choices[i].id)) {
            float scale = cardWidth / (float)cardTextures[choices[i].id].width;
            DrawCardImage(choices[i].id, pos, scale);
        }
    }
}
void UI::DrawGameOverScreen(){
    DrawRectangle(0, 0, Screen::VIRTUAL_WIDTH, Screen::VIRTUAL_HEIGHT, Fade(MAROON, 0.8f));
    DrawText("GAME OVER", 500, 300, 60, WHITE);
    DrawText("Your journey ends here...", 520, 380, 20, GRAY);
}
void UI::DrawVictoryScreen(){
    DrawRectangle(0, 0, Screen::VIRTUAL_WIDTH, Screen::VIRTUAL_HEIGHT, Fade(BLACK, 0.8f));
    DrawText("DEMO COMPLETED!", 400, 300, 50, GOLD);
    DrawText("Congratulations, Hero!", 520, 380, 20, RAYWHITE);
}

bool UI::IsStartButtonClicked(){
    Rectangle btn = { 540, 400, 200, 60 };
    return CheckCollisionPointRec(Screen::GetVirtualMouse(), btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}
bool UI::IsWarriorSelected() {
    Rectangle warriorBox = { 540, 200, 200, 350 };
    
    // 偵測滑鼠是否點擊了戰士框框
    if (CheckCollisionPointRec(Screen::GetVirtualMouse(), warriorBox) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        
        selectedClass = ClassType::WARRIOR; 
        
        return true;
    }
    return false;
}
bool UI::IsEndTurnButtonClicked(){
    Rectangle btn = { 1100, 620, 150, 50 };
    return CheckCollisionPointRec(Screen::GetVirtualMouse(), btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void UI::DrawCardImage(CardID id, Vector2 position, float scale){
    if (cardTextures.count(id)) {
        DrawTextureEx(cardTextures[id], position, 0.0f, scale, WHITE);
    }
}

int UI::GetClickedCardIndex(const std::vector<Card>& cards, bool isReward) {
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) return -1;

    Vector2 mousePos = Screen::GetVirtualMouse();
    
    
    const float aspect = 1408.0f / 1056.0f;
    float cardFinalWidth  = isReward ? 264.0f : 190.0f; // = 舊 1056*0.25 / 1056*0.18
    float cardFinalHeight = cardFinalWidth * aspect;
    float currentSpacing  = isReward ? 220.0f : 228.0f;

    float totalContentWidth = ((cards.size() - 1) * currentSpacing) + cardFinalWidth;
    
    float startX = (Screen::VIRTUAL_WIDTH - totalContentWidth) / 2.0f;
    float startY = isReward ? 250.0f : 480.0f;

    for (int i = (int)cards.size() - 1; i >= 0; i--) {
        float cardX = startX + (i * currentSpacing);

        Rectangle cardRect = { cardX, startY, cardFinalWidth, cardFinalHeight };

        if (CheckCollisionPointRec(mousePos, cardRect)) {
            return i;
        }
    }
    return -1;
}
