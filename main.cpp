#include "raylib.h"
#include "core/pipe.h"
#include "core/bfs_solver.h"
#include "core/restart_manager.h"
#include "render/renderer.h"              
#include "interact/camera_control.h"      
#include "interact/input_handler.h"  
#include"interact/pipe_selection.h"
#include "level/level_manager.h"         
// #include "ui/main_menu.h"
// #include "ui/level_select.h"
// #include "ui/hud.h"
// #include "ui/popup.h"

const int   SCREEN_W = 1024;
const int   SCREEN_H = 768;


// ============================================================
// main
// ============================================================
int main()
{
    // ----- 窗口初始化 -----
    InitWindow(SCREEN_W, SCREEN_H, "Pipes 3D");
    SetTargetFPS(60);
   // DisableCursor();   // 鼠标移动旋转视角时隐藏光标

    //运行时状态
    GameRuntime rt;

    //加载初始关卡
    LevelData level = LoadLevelByIndex(0);
    AttachLevelToRuntime(level, rt);
    SaveInitialState(level, rt);

    //初始化相机
    OrbitCamera orbitCam;
    Vector3 boardCenter = {
        (level.width - 1) * 0.5f * CELL_SIZE,
        (level.depth - 1) * 0.5f * CELL_SIZE,
        (level.height - 1) * 0.5f * CELL_SIZE
    };
    CameraInit(orbitCam,level);

    //初始化选择状态
    // ----- P3 选中状态（Vector3 格式）-----
    Vector3 selectedIndex;
    SelectionInit(selectedIndex);
   
    // 主循环
    while (!WindowShouldClose())
    {
        //全屏
        if (IsKeyPressed(KEY_F11)) ToggleFullscreen();

        float dt = GetFrameTime();

        //相机更新
        if (rt.state == GameState::PLAYING) {
            CameraUpdate(orbitCam);
        }
        Camera3D rc = CameraGetRaylib(orbitCam);

    
        // 状态机：输入 + 逻辑更新
        switch (rt.state)
        {
            // ----------------------------------------------------
        case GameState::MAIN_MENU:
            // ----------------------------------------------------
        {
            // [P5 待接入] UIDrawMainMenu() 内部处理输入
            break;
        }

        // ----------------------------------------------------
        case GameState::LEVEL_SELECT:
            // ----------------------------------------------------
        {
            // [P5 待接入] UIDrawLevelSelect() 内部处理输入
            break;
        }

        // ----------------------------------------------------
        case GameState::PLAYING:
        {
            // P3 输入处理 
            //P3 选中更新（鼠标拾取 + 方向键移动光标
            SelectionUpdate(selectedIndex, rc, level);
            // 将 P3 的 Vector3 选中状态同步到 GameRuntime
            if (selectedIndex.x >= 0) {
                rt.selectedCol = (int)selectedIndex.x;
                rt.selectedRow = (int)selectedIndex.y;
                rt.selectedLayer = (int)selectedIndex.z;
                rt.activeLayer = (int)selectedIndex.z;
            }
            else {
                rt.selectedCol = -1;
                rt.selectedRow = -1;
                rt.selectedLayer = -1;
            }
            // P3 管道旋转
            if (rt.selectedLayer >= 0) {
                Pipe& pipe = level.cells[rt.selectedLayer]
                    [rt.selectedRow]
                    [rt.selectedCol];
                bool rotated = HandlePipeRotation(selectedIndex,
                    pipe.rotationHistory);
                if (rotated) {
                    rt.moveCount++;
                    rt.boardChanged = true;
                }
            }

            // P1 BFS 连通检测
            if (rt.boardChanged) {
                rt.levelCompleted = SolveBFS(level);
                rt.boardChanged = false;
                rt.connectivityUpdated = true;

                if (rt.levelCompleted) {
                    rt.state = GameState::LEVEL_COMPLETE;
                    SaveProgress(rt.currentLevel + 1);
                }
            }

            // 计时
            rt.elapsedTime += dt;

            //关卡重置
            if (IsKeyPressed(KEY_R)) {
                ResetLevel(rt, level);
                SelectionInit(selectedIndex);
            }

            // 暂停
            if (IsKeyPressed(KEY_P))
                rt.state = GameState::PAUSED;

            break;
        }

        // ----------------------------------------------------
        case GameState::PAUSED:
            // ----------------------------------------------------
        {
            // [P5 待接入] 渲染阶段调用 UIDrawPausePopup()
            break;
        }

        // ----------------------------------------------------
        case GameState::LEVEL_COMPLETE:
            // ----------------------------------------------------
        {
            // [P5 待接入] 渲染阶段调用 UIDrawCompletePopup()
            break;
        }
        }

        // ========================================================
        // 渲染
        // ========================================================
        BeginDrawing();
        ClearBackground({ 248, 245, 242, 255 });

        switch (rt.state)
        {
            // ----------------------------------------------------
        case GameState::MAIN_MENU:
            // ----------------------------------------------------
        {
            // [P5 待接入]
            // int action = UIDrawMainMenu();
            // HandleMainMenuAction(action, rt, level);
            //
            // 临时占位：
            DrawText("Pipes 3D", SCREEN_W / 2 - MeasureText("Pipes 3D", 48) / 2, 200, 48,
                { 100, 180, 255, 255 });
            DrawText("3D立体水管解谜游戏", SCREEN_W / 2 - MeasureText("3D立体水管解谜游戏", 20) / 2, 260, 20, LIGHTGRAY);
            DrawText("按 ENTER 进入游戏", SCREEN_W / 2 - MeasureText("按 ENTER 进入游戏", 18) / 2, 400, 18, GRAY);

            if (IsKeyPressed(KEY_ENTER)) {
                level = LoadLevelByIndex(rt.currentLevel);
                AttachLevelToRuntime(level, rt);
                SaveInitialState(level, rt);

                boardCenter = {
                    (level.width - 1) * 0.5f * CELL_SIZE, //x
                    (level.depth - 1) * 0.5f * CELL_SIZE, //y
                    (level.height - 1) * 0.5f * CELL_SIZE //z
                };
                CameraInit(orbitCam, level);

                rt.state = GameState::PLAYING;
            }
            break;
        }

        // ----------------------------------------------------
        case GameState::LEVEL_SELECT:
            // ----------------------------------------------------
        {
            // [P5 待接入]
            // int maxUnlocked = LoadProgress();
            // bool backClicked = false;
            // int sel = UIDrawLevelSelect(maxUnlocked, backClicked);
            // HandleLevelSelectAction(sel, backClicked, rt, level, orbitCam);
            //
            // 临时占位：
            DrawText("选关界面", 50, 50, 30, WHITE);
            DrawText("（等 P5 接入）", 50, 90, 16, GRAY);
            DrawText("按 ESC 返回主菜单", 50, 140, 16, GRAY);
            if (IsKeyPressed(KEY_ESCAPE))
                rt.state = GameState::MAIN_MENU;
            break;
        }

        // ----------------------------------------------------
        case GameState::PLAYING:
        case GameState::PAUSED:
        case GameState::LEVEL_COMPLETE:
            // ----------------------------------------------------
        {
            // ---- P2 3D 场景渲染 ----
            BeginMode3D(rc);
            RenderBoard(level, rt);
            EndMode3D();

            // ---- P5 HUD（待接入） ----
            // UIDrawHUD(rt, level);
            //
            // 临时占位 HUD：
            DrawText(TextFormat("关卡: %d  步数: %d  时间: %.1fs",
                rt.currentLevel + 1, rt.moveCount, rt.elapsedTime),
                10, 10, 16, WHITE);

            // 选中状态提示
            if (rt.selectedLayer >= 0)
                DrawText(TextFormat("选中: (%d,%d,%d)  [←→↑↓]旋转",
                    rt.selectedLayer, rt.selectedCol, rt.selectedRow),
                    10, 30, 14, YELLOW);
            else
                DrawText("[←→↑↓]旋转  [R]重置  [ESC]暂停",
                    10, SCREEN_H - 30, 14, GRAY);

            // ---- P5 弹窗（待接入） ----
            // if (rt.state == PAUSED) {
            //     PopupAction pa = UIDrawPausePopup();
            //     HandlePauseAction(pa, rt, level, orbitCam);
            // }
            // if (rt.state == LEVEL_COMPLETE) {
            //     PopupAction ca = UIDrawCompletePopup(rt.elapsedTime, rt.moveCount);
            //     HandleCompleteAction(ca, rt, level, orbitCam);
            // }

            // 临时占位弹窗：
            if (rt.state == GameState::PAUSED) {
                DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 180 });
                DrawText("暂停中", SCREEN_W / 2 - MeasureText("暂停中", 32) / 2,
                    SCREEN_H / 2 - 20, 32, WHITE);
                DrawText("按 ESC 继续", SCREEN_W / 2 - MeasureText("按 ESC 继续", 16) / 2,
                    SCREEN_H / 2 + 25, 16, GRAY);
                if (IsKeyPressed(KEY_ESCAPE))
                    rt.state = GameState::PLAYING;
            }

            if (rt.state == GameState::LEVEL_COMPLETE) {
                DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 180 });
                DrawText("通关成功！", SCREEN_W / 2 - MeasureText("通关成功！", 32) / 2,
                    SCREEN_H / 2 - 30, 32, GREEN);
                DrawText(TextFormat("用时: %.1fs  步数: %d", rt.elapsedTime, rt.moveCount),
                    SCREEN_W / 2 - MeasureText(TextFormat("用时: %.1fs  步数: %d", rt.elapsedTime, rt.moveCount), 16) / 2,
                    SCREEN_H / 2 + 15, 16, WHITE);
                DrawText("按 ENTER 下一关  按 R 重玩  按 ESC 返回",
                    SCREEN_W / 2 - MeasureText("按 ENTER 下一关  按 R 重玩  按 ESC 返回", 14) / 2,
                    SCREEN_H / 2 + 45, 14, GRAY);

                if (IsKeyPressed(KEY_ENTER)) {
                    int next = rt.currentLevel + 1;
                    level = LoadLevelByIndex(next);
                    AttachLevelToRuntime(level, rt);
                    SaveInitialState(level, rt);

                    boardCenter = {
                        (level.width - 1) * 0.5f * CELL_SIZE,
                        (level.depth - 1) * 0.5f * CELL_SIZE,
                        (level.height - 1) * 0.5f * CELL_SIZE
                    };
                    CameraInit(orbitCam,level);

                    rt.state = GameState::PLAYING;
                }
                if (IsKeyPressed(KEY_R)) {
                    ResetLevel(rt, level);
                    rt.state = GameState::PLAYING;
                }
                if (IsKeyPressed(KEY_ESCAPE))
                    rt.state = GameState::LEVEL_SELECT;
            }
            break;
        }
        }

        DrawFPS(SCREEN_W - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}