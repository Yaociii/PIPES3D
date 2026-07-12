#include "raylib.h"
#include "core/pipe.h"
#include "core/bfs_solver.h"
#include "core/restart_manager.h"
#include "render/renderer.h"              
#include "interact/camera_control.h"      
#include "interact/input_handler.h"  
#include"interact/pipe_selection.h"
#include "level/level_manager.h"         
#include "ui/menu.h"
#include "ui/select.h"
//#include "ui/hud.h"
#include "ui/popup.h"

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

    //预加载初始关卡
    LevelData level = LoadLevelByIndex(0);
    AttachLevelToRuntime(level, rt);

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

    
        // 状态机：游戏中依照输入更新渲染
        switch (rt.state)
        {   
        case GameState::PLAYING:
        {

            if (rt.completeDelayTimer <= 0.0f) {
                // P3 输入处理 
                //P3 选中更新（鼠标拾取 + 方向键移动光标
                SelectionUpdate(selectedIndex, rc, level);
                // 将 P3 的 Vector3 选中状态同步到 GameRuntime
                if (selectedIndex.x >= 0) {
                    rt.selectedCol = (int)selectedIndex.x;
                    rt.selectedRow = (int)selectedIndex.z;
                    rt.selectedLayer = (int)selectedIndex.y;
                    rt.activeLayer = (int)selectedIndex.y;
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
                }
                // 通关延迟处理（在 boardChanged 检查之后、计时之前）
                if (rt.levelCompleted && rt.completeDelayTimer <= 0.0f) {
                    // 首次检测到通关：启动延迟，保存进度，播音效
                    rt.completeDelayTimer = 2.0f;
                    int maxUnlocked = LoadProgress();
                    if(rt.currentLevel+1>maxUnlocked) SaveProgress(rt.currentLevel + 1);
                    // AudioPlaySFX_Complete();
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
            }
            if (rt.completeDelayTimer > 0.0f) {
                rt.completeDelayTimer -= dt;
                if (rt.completeDelayTimer <= 0.0f) {
                    rt.state = GameState::LEVEL_COMPLETE;
                }
            }

            break;
        }
        default: break;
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
            int action = UIDrawMainMenu();
            switch (action) {
            case 1:rt.state = GameState::LEVEL_SELECT; break;
            case 2:rt.state=GameState::RULE;break;
            case 3:CloseWindow(); break;
            default:break;
            }

            break;
        }

        // ----------------------------------------------------
        case GameState::LEVEL_SELECT:
            // ----------------------------------------------------
        {
            int maxUnlocked = LoadProgress();
            bool backClicked = false;
            int sel = UIDrawLevelSelect(maxUnlocked, backClicked);
            if (backClicked) rt.state = GameState::MAIN_MENU;
            else if (sel != -1) {
                rt.state = GameState::PLAYING;
                //依据选关初始化
                level = LoadLevelByIndex(sel);
                rt.currentLevel = sel;
                AttachLevelToRuntime(level, rt);
                CameraInit(orbitCam, level);
                SelectionInit(selectedIndex);
            }
                
            break;
        }

        case GameState::RULE: {
            bool isClicked = false;
            DrawRule(isClicked);
            if (isClicked) {
                rt.state = GameState::MAIN_MENU;
            }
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

            //通关后暂停
            if (rt.completeDelayTimer > 0.0f) {
                int screenW = GetScreenWidth();
                int screenH = GetScreenHeight();
                const char* text = "Congrtualations!";
                int tw = MeasureText(text, screenH/8);
                // 渐入效果：前 0.5 秒文字从透明到不透明
                float alpha = 2.0f - (rt.completeDelayTimer / 1.0f);
                if (alpha > 1.0f) alpha = 1.0f;
                DrawText(text, screenW / 2 - tw / 2, 7*screenH / 16, screenH / 8,
                    Fade(GREEN, alpha));
            }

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

            
            if (rt.state == GameState::PAUSED) {
                PopupAction pa = UIDrawPausePopup();
                switch (pa) {
                case PopupAction::RESUME: {
                    rt.state = GameState::PLAYING;
                    break;
                }
                case PopupAction::RESTART: {
                    rt.state = GameState::PLAYING;
                    ResetLevel(rt, level);
                    SelectionInit(selectedIndex);
                    break;
                }
                case PopupAction::BACK_TO_MENU: {
                    rt.state = GameState::MAIN_MENU;
                    break;
                }
                                              //case PopupAction::BACK_TO_LEVEL_SELECT:
                case PopupAction::NONE:break;

                }
            }
             
            if (rt.state == GameState::LEVEL_COMPLETE) {
                PopupAction ca = UIDrawCompletePopup(rt.elapsedTime, rt.moveCount);
                switch (ca) {
                case PopupAction::NONE:break;
                case PopupAction::REPLAY: {
                    rt.state = GameState::PLAYING;
                    ResetLevel(rt, level);
                    SelectionInit(selectedIndex);
                    break;
                }
                case PopupAction::NEXT_LEVEL: {
                    rt.currentLevel++;                           
                    level = LoadLevelByIndex(rt.currentLevel);   
                    AttachLevelToRuntime(level, rt);             
                    CameraInit(orbitCam, level);                
                    SelectionInit(selectedIndex);
                    rt.state = GameState::PLAYING;
                    break;
                }
                case PopupAction::BACK_TO_MENU: {
                    rt.state = GameState::MAIN_MENU;
                    break;
                }
                //case PopupAction::BACK_TO_LEVEL_SELECT:
               }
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