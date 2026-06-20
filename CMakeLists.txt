cmake_minimum_required(VERSION 3.14)
project(OOP_Raylib_Lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/*.cpp"
    "${SRC_DIR}/*.h"
)

if(NOT SOURCES)
    message(FATAL_ERROR "No source files were found in ${SRC_DIR}")
endif()

# ============================================================
# 取得 raylib（桌面與 Web 走不同路徑）
#   桌面：維持原本流程 -> find_package，找不到才 FetchContent 編 5.5
#   Web ：絕不 find_package（避免誤抓系統/桌面版 raylib）；一律 FetchContent，
#         且必須在 FetchContent_MakeAvailable 之前把 raylib 的 PLATFORM 設成 Web，
#         raylib 才會改用 Web/GLES 後端而非桌面 GLFW。
# ============================================================
include(FetchContent)

if(EMSCRIPTEN)
    set(PLATFORM Web CACHE STRING "" FORCE)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    message(STATUS "[WEB] Fetching raylib 5.5 and building for Emscripten (PLATFORM=Web)...")
    set(FETCHCONTENT_QUIET OFF)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
else()
    find_package(raylib 5 QUIET)
    if(NOT raylib_FOUND)
        message(STATUS "raylib not found locally. Fetching raylib from GitHub...")
        set(FETCHCONTENT_QUIET OFF)
        FetchContent_Declare(
            raylib
            GIT_REPOSITORY https://github.com/raysan5/raylib.git
            GIT_TAG 5.5
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(raylib)
    endif()
endif()

# ============================================================
# 可執行檔
# ============================================================
add_executable(${PROJECT_NAME} ${SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "worstCardGame")

# 本機 include/ 內自帶桌面版 raylib.h，只在非 Web 時掛上，
# 避免 web 編到桌面版標頭、與 FetchContent 重編的 raylib 標頭衝突。
target_include_directories(${PROJECT_NAME} PRIVATE "${SRC_DIR}")
if(NOT EMSCRIPTEN)
    target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/include")
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# ============================================================
# 平台分流
# ============================================================
if(EMSCRIPTEN)
    # game.cpp 用 #if defined(PLATFORM_WEB)，但 emscripten 只自動定義 __EMSCRIPTEN__，
    # raylib 內部的 PLATFORM_WEB 是它自己 target 的 PRIVATE define、不會傳到遊戲，
    # 所以必須在這裡對自己的可執行檔補定義，否則 web 會走進阻塞迴圈卡死白畫面。
    target_compile_definitions(${PROJECT_NAME} PRIVATE PLATFORM_WEB)

    # 產出 .html（連同 .js / .wasm / .data），瀏覽器可直接開。
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html")

    target_link_options(${PROJECT_NAME} PRIVATE
        "-sUSE_GLFW=3"               # raylib(Web) 的視窗/輸入後端
        "-sALLOW_MEMORY_GROWTH=1"    # 一次載入 40+ 張貼圖時讓 wasm 堆可動態擴張
        "-sFORCE_FILESYSTEM=1"       # 確保檔案系統被連入（搭配 --preload-file）
        # 自訂 HTML 外殼：canvas 等比例填滿視窗、置中黑邊，取代 emscripten 預設開發頁
        "--shell-file" "${CMAKE_SOURCE_DIR}/shell.html"
        # 把專案根目錄 resources/ 打包進 .data 並掛到虛擬 FS 的 "resources"，
        # 對應程式裡 "resources/0.png" / "resources/warrior.png" 等相對路徑。
        "--preload-file" "${CMAKE_SOURCE_DIR}/resources@resources"
    )
else()
    # ---- 桌面專屬（web 下絕不可進來）----
    # lib/win/libraylib.a 是 MinGW 桌面靜態庫，wasm-ld 無法解析，必須隔離。
    if(WIN32)
        target_link_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/lib/win")
    endif()

    if(APPLE)
        target_link_libraries(${PROJECT_NAME} PRIVATE "-framework Cocoa")
    endif()

    # 桌面才需要把資源複製到執行檔旁；web 已用 --preload-file 處理。
    if(EXISTS "${CMAKE_SOURCE_DIR}/resources")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                    "${CMAKE_SOURCE_DIR}/resources"
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/resources"
            COMMENT "Copying assets to output directory"
        )
    endif()
endif()
