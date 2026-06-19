#ifndef DEBUG_H
#define DEBUG_H
#include <iostream>

// ===== Debug 訊息開關 =====
// 設成 1 開啟所有除錯訊息；設成 0 全部關閉（網頁版建議關閉，避免 console 噪音）。
#ifndef GAME_DEBUG
#define GAME_DEBUG 0
#endif

#if GAME_DEBUG
    // 用法：DBG("[DEBUG] 玩家造成 " << damage << " 傷害");
    #define DBG(msg) do { std::cout << msg << std::endl; } while (0)
#else
    #define DBG(msg) do {} while (0)
#endif

#endif
