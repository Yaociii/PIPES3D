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
#include "ui/hud.h"
#include "ui/popup.h"
#include"ui/settings.h"
#include"audio/audio_manager.h"

const int   SCREEN_W = 1024;
const int   SCREEN_H = 768;


int main()
{
    // 窗口初始化
    InitWindow(SCREEN_W, SCREEN_H, "Pipes 3D");
    SetTargetFPS(60);

    //音频初始化
    AudioInit();
   
    //初始化字体
    extern int LARGE;
    extern int BIG;
    extern int MIDDLE;
    extern int SMALL;
    LARGE = (int)(0.13 * GetScreenHeight());
    BIG = (int)(0.065 * GetScreenHeight());
    MIDDLE = (int)(0.052 * GetScreenHeight());
    SMALL = (int)(0.0325 * GetScreenHeight());

    //运行时状态
    GameRuntime rt;


    //导入游戏配置
    LoadConfig(rt.config);
    AudioSetMusicVolume(rt.config.musicVolume);
    AudioSetSFXVolume(rt.config.sfxVolume);
    if (rt.config.fullscreen) {
        ToggleFullscreen(); 
    }
   
    //预加载初始关卡
    LevelData level = LoadLevelByIndex(0);
    AttachLevelToRuntime(level, rt);
    AudioPlayBGM_Menu();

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
    Vector3 selectedIndex,lastindex;
    SelectionInit(selectedIndex);

    // 主循环
    while (!WindowShouldClose())
    {
        //播放背景音乐
        AudioUpdate();

        //全屏
        if (IsKeyPressed(KEY_F11)) {
            //调整窗口
            ToggleFullscreen();
            rt.config.fullscreen = !rt.config.fullscreen;
            SaveConfig(rt.config); 

            //字体适应
            LARGE = (int)(0.13 * GetScreenHeight());
            BIG = (int)(0.065 * GetScreenHeight());
            MIDDLE = (int)(0.052 * GetScreenHeight());
            SMALL = (int)(0.0325 * GetScreenHeight());
        }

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
                if(selectedIndex!=lastindex)  AudioPlaySFX_Select();
                lastindex = selectedIndex;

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
                        AudioPlaySFX_Rotate();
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
                    AudioPlaySFX_Complete();
                }
                

                // 计时
                rt.elapsedTime += dt;

                //关卡重置
                if (IsKeyPressed(KEY_R)) {
                    ResetLevel(rt, level);
                    SelectionInit(selectedIndex);
                    AudioPlaySFX_Reset();
                }

                // 暂停
                if (IsKeyPressed(KEY_P)) {
                    rt.state = GameState::PAUSED;
                    AudioPlaySFX_PageTurn();
                }
            }

            if (rt.completeDelayTimer > 0.0f) {
                rt.completeDelayTimer -= dt;
                if (rt.completeDelayTimer <= 0.0f) {
                    rt.state = GameState::LEVEL_COMPLETE;
                    AudioPlayBGM_Complete();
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
            if(action)  AudioPlaySFX_PageTurn();
            switch (action) {
            case 1:rt.state = GameState::LEVEL_SELECT; break;
            case 2:rt.state=GameState::RULE;break;
            case 3: { AudioClose(); SaveConfig(rt.config); CloseWindow(); break;}
            case 4:rt.state = GameState::SETTINGS; break;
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
            if (backClicked) {
                rt.state = GameState::MAIN_MENU;
                AudioPlaySFX_PageTurn();
            }
            else if (sel != -1) {
                rt.state = GameState::PLAYING;
                //依据选关初始化
                level = LoadLevelByIndex(sel);
                rt.currentLevel = sel;
                AttachLevelToRuntime(level, rt);
                CameraInit(orbitCam, level);
                SelectionInit(selectedIndex);
                //音效及音乐切换
                AudioPlayBGM_Game();
                AudioPlaySFX_PageTurn();
            }
                
            break;
        }

        case GameState::RULE: {
            bool isClicked = false;
            DrawRule(isClicked);
            if (isClicked) {
                rt.state = GameState::MAIN_MENU;
                AudioPlaySFX_PageTurn();
            }
            break;
        }
       
        case GameState::SETTINGS:
        {
            bool back = UIDrawSettings(rt.config);
            if (back) {
                rt.state = GameState::MAIN_MENU;
                SaveConfig(rt.config);
                AudioPlaySFX_PageTurn();
            }
            break;
        }

        case GameState::PLAYING:
        case GameState::PAUSED:
        case GameState::LEVEL_COMPLETE:
        {
            //P2 3D 场景渲染 
            BeginMode3D(rc);
            RenderBoard(level, rt);
            EndMode3D();

            //通关后暂停2s
            if (rt.completeDelayTimer > 0.0f) {
                int screenW = GetScreenWidth();
                int screenH = GetScreenHeight();
                const char* text = "Congratulations!";
                int tw = MeasureText(text, screenH/8);
                // 渐入效果：前 0.5 秒文字从透明到不透明
                float alpha = 2.0f - (rt.completeDelayTimer / 1.0f);
                if (alpha > 1.0f) alpha = 1.0f;
                DrawText(text, screenW / 2 - tw / 2, 7*screenH / 16, screenH / 8,
                    Fade(GREEN, alpha));
            }

            //P5 HUD
             DrawHUD(rt.elapsedTime,rt.moveCount, rt.currentLevel+1);
            
           
            if (rt.state == GameState::PAUSED) {
                PopupAction pa = UIDrawPausePopup();
                switch (pa) {
                case PopupAction::RESUME: {
                    rt.state = GameState::PLAYING;
                    AudioPlaySFX_PageTurn();
                    break;
                }
                case PopupAction::RESTART: {
                    rt.state = GameState::PLAYING;
                    AudioPlaySFX_Reset();
                    ResetLevel(rt, level);
                    SelectionInit(selectedIndex);
                    break;
                }
                case PopupAction::BACK_TO_MENU: {
                    rt.state = GameState::MAIN_MENU;
                    AudioPlaySFX_PageTurn();
                    AudioPlayBGM_Menu();
                    break;
                }
                case PopupAction::BACK_TO_SELECT: {
                    rt.state = GameState::LEVEL_SELECT;
                    AudioPlaySFX_PageTurn();
                    AudioPlayBGM_Menu();
                    break;
                }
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
                    AudioPlayBGM_Game();
                    AudioPlaySFX_Reset();
                    break;
                }
                case PopupAction::NEXT_LEVEL: {
                    rt.currentLevel++;                           
                    level = LoadLevelByIndex(rt.currentLevel);   
                    AttachLevelToRuntime(level, rt);             
                    CameraInit(orbitCam, level);                
                    SelectionInit(selectedIndex);
                    rt.state = GameState::PLAYING;
                    AudioPlayBGM_Game();
                    AudioPlaySFX_PageTurn();
                    break;
                }
                case PopupAction::BACK_TO_MENU: {
                    rt.state = GameState::MAIN_MENU;
                    AudioPlayBGM_Menu();
                    AudioPlaySFX_PageTurn();
                    break;
                }
                case PopupAction::BACK_TO_SELECT: {
                    rt.state = GameState::LEVEL_SELECT;
                    AudioPlayBGM_Menu();
                    AudioPlaySFX_PageTurn();
                    break;
                }
               }
            }

           
            
            
            break;
        }
        }

       
        EndDrawing();
    }

    AudioClose();
    SaveConfig(rt.config);
    CloseWindow();
    return 0;
}