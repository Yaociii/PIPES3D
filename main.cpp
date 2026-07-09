
#include "raylib.h"
#include "pipe.h"
#include "bfs_solver.h"
#include "restart_manager.h"

#include "raymath.h"
#include <vector>


#include "input_handler.h"
#include "camera_control.h"
#include "pipe_selection.h"
#include "renderer.h"          // P2: RenderBoard
#include "level_data.h"         // P4: BuildLevelXX
#include "level_manager.h"      // P4: LoadLevelByIndex, AttachLevelToRuntime, Save/LoadProgress
#include "main_menu.h"             // P5: UIDrawMainMenu
#include "level_select.h"          // P5: UIDrawLevelSelect
#include "hud.h"                   // P5: UIDrawHUD
#include "popup.h"                 // P5: UIDrawPausePopup, UIDrawCompletePopup

// 全局网格与渲染配置
#define GRID_SIZE 4 //决定是GRID_SIZE阶魔方
#define BLOCK_SIZE 2.0f
#define GAP 0.05f


int main() {
    int screenWidth = 1250;
    int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Pipe Game");
    SetTargetFPS(60);

    // ========== 初始化 ==========
    // 1. 轨道相机
    OrbitCamera orbitCam;
    CameraInit(orbitCam, GRID_SIZE, BLOCK_SIZE, GAP);

    // 2. 网格方块数据
    

    // 3. 选中与旋转状态
    int selectedIndex = -1;  //选中方块的索引
    std::vector<int> rotationHistory;
    SelectionInit(selectedIndex);

    // ========== 主循环 ==========
    while (!WindowShouldClose()) {
       
        if (selectedIndex >= 0 && selectedIndex < totalBlocks) {
            Vector3 selectedPos = positions[selectedIndex]; //positons是存储水管的数组
            DrawCube(selectedPos, BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, Fade(RED, 0.3f);
    }

    CloseWindow();
    return 0;
}