#include "Screen.h"
#include <cmath> // fminf

namespace Screen {

float GetScale() {
    float winW = (float)GetScreenWidth();
    float winH = (float)GetScreenHeight();
    // 取較小邊 → 整張畫布完整顯示、維持 16:9，不會被裁切或變形。
    return fminf(winW / VIRTUAL_WIDTH, winH / VIRTUAL_HEIGHT);
}

Camera2D GetCamera() {
    float scale = GetScale();
    Camera2D cam = { 0 };
    cam.target   = (Vector2){ 0.0f, 0.0f };       // 畫布原點對齊
    cam.offset   = (Vector2){                       // 置中：把畫布推到視窗中央(黑邊)
        (GetScreenWidth()  - VIRTUAL_WIDTH  * scale) * 0.5f,
        (GetScreenHeight() - VIRTUAL_HEIGHT * scale) * 0.5f
    };
    cam.rotation = 0.0f;
    cam.zoom     = scale;                           // 等比例縮放
    return cam;
}

Vector2 GetVirtualMouse() {
    // 用相機反推：視窗滑鼠座標 → 畫布座標(自動處理縮放與黑邊位移)。
    Vector2 v = GetScreenToWorld2D(GetMousePosition(), GetCamera());

    // 夾在畫布範圍內，避免點在黑邊上時得到負座標而誤觸邊緣元件。
    if (v.x < 0) v.x = 0;
    if (v.y < 0) v.y = 0;
    if (v.x > VIRTUAL_WIDTH)  v.x = VIRTUAL_WIDTH;
    if (v.y > VIRTUAL_HEIGHT) v.y = VIRTUAL_HEIGHT;
    return v;
}

} // namespace Screen
