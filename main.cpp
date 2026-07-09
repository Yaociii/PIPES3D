
#include "raylib.h"
#include "pipe.h"
#include "bfs_solver.h"
#include "restart_manager.h"

#include "raymath.h"
#include <vector>

#include "pipe.h"
#include "input_handler.h"
#include "camera_control.h"
#include "pipe_selection.h"
//#include "render/renderer.h"          // P2: RenderBoard
//#include "level/level_data.h"         // P4: BuildLevelXX
//#include "level/level_manager.h"      // P4: LoadLevelByIndex, AttachLevelToRuntime, Save/LoadProgress
//#include "ui/main_menu.h"             // P5: UIDrawMainMenu
//#include "ui/level_select.h"          // P5: UIDrawLevelSelect
//#include "ui/hud.h"                   // P5: UIDrawHUD
//#include "ui/popup.h"                 // P5: UIDrawPausePopup, UIDrawCompletePopup

// 全局网格与渲染配置
#define GRID_SIZE 4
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
    constexpr int totalBlocks = GRID_SIZE * GRID_SIZE * GRID_SIZE;
    Vector3 positions[totalBlocks] = { 0 };
    Color blockColors[totalBlocks] = { 0 };
    float cellShape = BLOCK_SIZE + GAP;
    float gridOffset = (GRID_SIZE - 1) / 2.0f;

    int index = 0;
    for (int x = 0; x < GRID_SIZE; x++) {
        for (int z = 0; z < GRID_SIZE; z++) {
            for (int y = 0; y < GRID_SIZE; y++) {
                positions[index] = Vector3{
                    (x - gridOffset) * cellShape,
                    (y - gridOffset) * cellShape,
                    (z - gridOffset) * cellShape
                };
                blockColors[index] = Color{
                    (unsigned char)GetRandomValue(100, 200),
                    (unsigned char)GetRandomValue(100, 200),
                    (unsigned char)GetRandomValue(100, 200),
                    255
                };
                index++;
            }
        }
    }

    // 3. 选中与旋转状态
    int selectedIndex = -1;
    std::vector<int> rotationHistory;
    SelectionInit(selectedIndex);

    // ========== 主循环 ==========
    while (!WindowShouldClose()) {
        // 1. 输入同步（必须放在最前面）
        InputUpdate();

        // 2. 相机更新
        CameraUpdate(orbitCam);
        Camera3D rayCam = CameraGetRaylib(orbitCam);

        // 3. 选中与旋转逻辑
        SelectionUpdate(selectedIndex, rayCam, positions, totalBlocks, BLOCK_SIZE);
        bool boardChanged = HandlePipeRotation(selectedIndex, rotationHistory);
        // 后续对接：if(boardChanged) 调用BFS重算连通性

        // ========== 渲染 ==========
        BeginDrawing();
        ClearBackground(SKYBLUE);
        BeginMode3D(rayCam);

        // 所有方块线框渲染
        for (int i = 0; i < totalBlocks; i++) {
            DrawCubeWires(positions[i], BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, blockColors[i]);
        }

        // 选中高亮
        if (selectedIndex >= 0 && selectedIndex < totalBlocks) {
            DrawCube(positions[selectedIndex], BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, Fade(RED,0.3f));
            DrawCubeWires(positions[selectedIndex], BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, MAROON);
            DrawCubeWires(positions[selectedIndex], BLOCK_SIZE + 0.2f, BLOCK_SIZE + 0.2f, BLOCK_SIZE + 0.2f, GREEN);
        }

        DrawGrid(10, 1.0f);
        EndMode3D();
        DrawText("Left click penetrate | Shift+left click surface | WASD move | Right drag rotate | Wheel zoom", 10, 10, 16, BLACK);
        DrawText("Shift + Arrow keys rotate pipe", 10, 32, 16, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}