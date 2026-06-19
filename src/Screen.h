#ifndef SCREEN_H
#define SCREEN_H
#include "raylib.h"

// ===== 畫布(虛擬解析度)與座標換算 =====
// 整個遊戲永遠畫在一張固定 1280x720 的「畫布」(RenderTexture)上，
// 再等比例縮放、置中印到實際視窗(letterbox，多出來補黑邊)。
// 所有排版與點擊判定都用「畫布座標」，滑鼠則靠 GetVirtualMouse() 換算回畫布座標。
namespace Screen {
    constexpr int VIRTUAL_WIDTH  = 1280;
    constexpr int VIRTUAL_HEIGHT = 720;

    // 畫布縮放係數：取視窗寬高比中較小者，確保整張畫布塞得進視窗且不變形。
    float GetScale();

    // 「畫布座標 → 視窗」的縮放+置中變換。繪製時 BeginMode2D(GetCamera())，
    // 內容就會等比例縮放、置中顯示，且在視窗原生解析度下繪製(清晰)。
    Camera2D GetCamera();

    // 把真實視窗的滑鼠座標換算成畫布(1280x720)座標。
    Vector2 GetVirtualMouse();
}

#endif
