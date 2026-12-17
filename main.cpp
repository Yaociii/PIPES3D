#include "raylib.h"
#include "core/pipe.h"
#include "core/bfs_solver.h"
#include "core/restart_manager.h"
#include "render/renderer.h"
#include "render/board_visual.h"
#include "interact/camera_control.h"
#include "interact/input_handler.h"
#include "interact/pipe_selection.h"
#include "level/level_manager.h"
#include "ui/ui.h"
#include "ui/i18n.h"
#include "ui/font_manager.h"
#include "ui/menu.h"
#include "ui/select.h"
#include "ui/hud.h"
#include "ui/popup.h"
#include "ui/settings.h"
#include "ui/tutorial.h"
#include "audio/audio_manager.h"
#include "interact/ime_guard.h"
#include <algorithm>

const int SCREEN_W = 1152;
const int SCREEN_H = 768;

static void TriggerHintAction(LevelData& level, GameRuntime& rt, Vector3& selectedIndex) {
    rt.tutUsedHint = true;

    // 阶段 2：当前已高亮目标管道，且它仍然未对齐 -> 直接自动旋转到位！
    if (rt.hintActive) {
        const Pipe& target = level.cells[rt.hintPos.layer][rt.hintPos.row][rt.hintPos.col];
        if (target.getInterfaceMask() != rt.hintTargetMask) {
            if (ApplyHintRotation(level, rt.hintPos, rt.hintTargetMask)) {
                rt.moveCount++;
                rt.hintCount++;
                rt.boardChanged = true;
                rt.hintActive = false;
                rt.hintNoneFound = false;
                rt.hintToastTimer = 0.0f;
                selectedIndex = { (float)rt.hintPos.col, (float)rt.hintPos.layer, (float)rt.hintPos.row };
                AudioPlaySFX_Rotate();
                return;
            }
        }
        rt.hintActive = false;
    }

    // 阶段 1：查找通水前沿下一个需要调整的管道，高亮并显示正确朝向虚影
    GridPos pos;
    uint8_t mask = 0;
    if (FindFrontierHint(level, pos, mask)) {
        rt.hintActive = true;
        rt.hintPos = pos;
        rt.hintTargetMask = mask;
        rt.hintNoneFound = false;
        rt.hintToastTimer = 4.0f;

        // 自动选中目标管道，若当前开启了层级透视且目标层被隐藏则自动切到目标层
        selectedIndex = { (float)pos.col, (float)pos.layer, (float)pos.row };
        if (rt.layerFilter >= 0 && pos.layer > rt.layerFilter) {
            rt.layerFilter = pos.layer;
        }
        AudioPlaySFX_Select();
    } else {
        rt.hintActive = false;
        rt.hintNoneFound = true;
        rt.hintToastTimer = 3.0f;
    }
}

static void StartLevelByIndex(int levelIdx, LevelData& level, GameRuntime& rt, OrbitCamera& orbitCam, Vector3& selectedIndex) {
    level = LoadLevelByIndex(levelIdx);
    rt.currentLevel = levelIdx;
    AttachLevelToRuntime(level, rt);
    CameraInit(orbitCam, level);
    SelectionInit(selectedIndex);
    TutorialOnLevelStart(levelIdx);
    rt.state = GameState::PLAYING;
    AudioPlayBGM_Game();
}

int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "Pipes 3D");
    SetExitKey(KEY_NULL); // 防止 ESC 直接关掉整个游戏窗口
    SetTargetFPS(60);

    AudioInit();
    RendererInit();
    UpdateFontSizes();

    GameRuntime rt;
    DisableGameInputEditor(GetWindowHandle());

    // 导入配置（含语言、音量、全屏）
    LoadConfig(rt.config);
    PixelFontInit();
    AudioSetMusicVolume(rt.config.musicVolume);
    AudioSetSFXVolume(rt.config.sfxVolume);
    if (rt.config.fullscreen) {
        ToggleFullscreen();
        UpdateFontSizes();
    }

    // 预加载首关与进度存档
    PlayerProgress progress = LoadPlayerProgress();
    LevelData level = LoadLevelByIndex(0);
    AttachLevelToRuntime(level, rt);
    AudioPlayBGM_Menu();

    OrbitCamera orbitCam;
    CameraInit(orbitCam, level);

    Vector3 selectedIndex, lastIndex;
    SelectionInit(selectedIndex);
    lastIndex = selectedIndex;

    bool prevMouseBlockedByUI = false;
    bool exitRequested = false;

    while (!WindowShouldClose() && !exitRequested)
    {
        AudioUpdate();

        // F11 全屏切换
        if (IsKeyPressed(KEY_F11)) {
            ToggleFullscreen();
            rt.config.fullscreen = !rt.config.fullscreen;
            SaveConfig(rt.config);
            UpdateFontSizes();
        }

        float dt = GetFrameTime();

        // 相机与旋转平滑动画更新
        if (rt.state == GameState::PLAYING) {
            CameraUpdate(orbitCam, &rt, prevMouseBlockedByUI);
            UpdateBoardAnimations(level, dt);
        } else if (rt.state == GameState::PAUSED || rt.state == GameState::LEVEL_COMPLETE) {
            UpdateBoardAnimations(level, dt);
        }
        Camera3D rc = CameraGetRaylib(orbitCam);

        // 提示提示条倒计时
        if (rt.hintToastTimer > 0.0f) {
            rt.hintToastTimer -= dt;
        }

        // ===== 逻辑更新 =====
        if (rt.state == GameState::PLAYING)
        {
            if (rt.completeDelayTimer <= 0.0f) {
                SelectionUpdate(selectedIndex, rc, level, rt, prevMouseBlockedByUI);

                if (selectedIndex.x >= 0) {
                    rt.selectedCol   = (int)selectedIndex.x;
                    rt.selectedRow   = (int)selectedIndex.z;
                    rt.selectedLayer = (int)selectedIndex.y;
                    rt.activeLayer   = (int)selectedIndex.y;
                } else {
                    rt.selectedCol = rt.selectedRow = rt.selectedLayer = -1;
                }
                if (selectedIndex.x != lastIndex.x || selectedIndex.y != lastIndex.y || selectedIndex.z != lastIndex.z) {
                    if (selectedIndex.x >= 0) AudioPlaySFX_Select();
                }
                lastIndex = selectedIndex;

                // 管道旋转（默认 WASD/方向键/小键盘；精选模式下方向键仍可旋转）
                if (rt.selectedLayer >= 0) {
                    Pipe& pipe = level.cells[rt.selectedLayer][rt.selectedRow][rt.selectedCol];
                    bool rotated = HandlePipeRotation(selectedIndex, pipe, rt.precisionSelectMode);
                    if (rotated) {
                        rt.moveCount++;
                        rt.boardChanged = true;
                        rt.tutRotatedPipe = true;
                        AudioPlaySFX_Rotate();

                        // 如果玩家自己把提示目标转到位了，自动清除虚影
                        if (rt.hintActive &&
                            rt.selectedLayer == rt.hintPos.layer &&
                            rt.selectedRow   == rt.hintPos.row &&
                            rt.selectedCol   == rt.hintPos.col &&
                            pipe.getInterfaceMask() == rt.hintTargetMask) {
                            rt.hintActive = false;
                            rt.hintToastTimer = 0.0f;
                        }
                    }
                }

                // H 键触发两段式前沿提示
                if (IsKeyPressed(KEY_H)) {
                    TriggerHintAction(level, rt, selectedIndex);
                }

                // BFS 多源连通与冲突检测
                if (rt.boardChanged) {
                    rt.levelCompleted = SolveBFS(level, &rt);
                    rt.boardChanged = false;
                    rt.connectivityUpdated = true;
                }

                // 首次通关处理（标记真实通关并解锁下一关）
                if (rt.levelCompleted && rt.completeDelayTimer <= 0.0f) {
                    rt.completeDelayTimer = 1.8f;
                    rt.hintActive = false;
                    if (rt.currentLevel < ENDLESS_LEVEL_INDEX) {
                        progress.markCleared(rt.currentLevel);
                        SavePlayerProgress(progress);
                    }
                    AudioPlaySFX_Complete();
                }

                rt.elapsedTime += dt;

                // R 重置关卡
                if (IsKeyPressed(KEY_R)) {
                    ResetLevel(rt, level);
                    SelectionInit(selectedIndex);
                    SolveBFS(level, &rt);
                    AudioPlaySFX_Reset();
                }

                // P / ESC 暂停
                if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                    rt.state = GameState::PAUSED;
                    AudioPlaySFX_PageTurn();
                }
            } else {
                rt.completeDelayTimer -= dt;
                if (rt.completeDelayTimer <= 0.0f) {
                    rt.state = GameState::LEVEL_COMPLETE;
                    AudioPlayBGM_Complete();
                }
            }
        }

        // ===== 渲染 =====
        BeginDrawing();
        ClearBackground(PX_BG_TOP);

        prevMouseBlockedByUI = false;

        switch (rt.state)
        {
        case GameState::MAIN_MENU:
        {
            int action = UIDrawMainMenu(rt.config);
            if (action) AudioPlaySFX_PageTurn();
            switch (action) {
                case 1: rt.state = GameState::LEVEL_SELECT; break;
                case 2:
                    rt.ruleReturnState = GameState::MAIN_MENU;
                    rt.state = GameState::RULE;
                    break;
                case 3: exitRequested = true; break;
                case 4: rt.state = GameState::SETTINGS; break;
                default: break;
            }
            break;
        }

        case GameState::LEVEL_SELECT:
        {
            bool backClicked = false;
            int sel = UIDrawLevelSelect(progress, backClicked);
            if (backClicked) {
                rt.state = GameState::MAIN_MENU;
                AudioPlaySFX_PageTurn();
            } else if (sel != -1) {
                StartLevelByIndex(sel, level, rt, orbitCam, selectedIndex);
                AudioPlaySFX_PageTurn();
            }
            break;
        }

        case GameState::RULE:
        {
            bool isClicked = false;
            DrawRule(isClicked);
            if (isClicked) {
                rt.state = rt.ruleReturnState;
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
            // 1. 2D 暖色像素渐变背景
            DrawCozyBackdrop();

            // 2. 3D 体素棋盘与管道渲染
            BeginMode3D(rc);
            RenderBoard(level, rt);
            EndMode3D();

            // 3. 通关后 1.8 秒像素风祝贺横幅
            if (rt.completeDelayTimer > 0.0f) {
                float sw = (float)GetScreenWidth();
                float sh = (float)GetScreenHeight();
                float alpha = std::min(1.0f, (1.8f - rt.completeDelayTimer) * 2.5f);
                const char* text = Tr(TextId::HUD_CONGRATS);
                float bw = std::min(460.0f, sw * 0.6f);
                Rectangle banner = { (sw - bw) * 0.5f, sh * 0.42f, bw, 86.0f };
                DrawPixelPanel(banner, Fade(PX_GREEN, alpha * 0.95f), Fade(PX_BORDER, alpha), 3, 6);
                DrawPixelTextCentered(text, sw * 0.5f, banner.y + 22.0f, PX_H1, Fade(WHITE, alpha));
            }

            // 4. 像素 HUD + 按钮响应
            HudAction hudAct = DrawHUD(level, rt);
            if (hudAct.mouseOverUI) prevMouseBlockedByUI = true;

            // 5. 互动式渐进教学卡片（仅在 PLAYING 且对应教学关显示）
            if (rt.state == GameState::PLAYING && rt.completeDelayTimer <= 0.0f) {
                if (DrawTutorialOverlay(level, rt)) {
                    prevMouseBlockedByUI = true;
                }
                if (hudAct.clickedHint) {
                    TriggerHintAction(level, rt, selectedIndex);
                }
                if (hudAct.clickedRestart) {
                    ResetLevel(rt, level);
                    SelectionInit(selectedIndex);
                    SolveBFS(level, &rt);
                    AudioPlaySFX_Reset();
                }
                if (hudAct.clickedPause) {
                    rt.state = GameState::PAUSED;
                    AudioPlaySFX_PageTurn();
                }
            }

            // 6. 暂停弹窗
            if (rt.state == GameState::PAUSED) {
                prevMouseBlockedByUI = true;
                PopupAction pa = UIDrawPausePopup();
                switch (pa) {
                case PopupAction::RESUME:
                    rt.state = GameState::PLAYING;
                    AudioPlaySFX_PageTurn();
                    break;
                case PopupAction::RESTART:
                    rt.state = GameState::PLAYING;
                    ResetLevel(rt, level);
                    SelectionInit(selectedIndex);
                    SolveBFS(level, &rt);
                    AudioPlaySFX_Reset();
                    break;
                case PopupAction::OPEN_RULE:
                    rt.ruleReturnState = GameState::PAUSED;
                    rt.state = GameState::RULE;
                    AudioPlaySFX_PageTurn();
                    break;
                case PopupAction::BACK_TO_MENU:
                    rt.state = GameState::MAIN_MENU;
                    AudioPlaySFX_PageTurn();
                    AudioPlayBGM_Menu();
                    break;
                case PopupAction::BACK_TO_SELECT:
                    rt.state = GameState::LEVEL_SELECT;
                    AudioPlaySFX_PageTurn();
                    AudioPlayBGM_Menu();
                    break;
                default: break;
                }
            }

            // 7. 结算弹窗
            if (rt.state == GameState::LEVEL_COMPLETE) {
                prevMouseBlockedByUI = true;
                bool isEndless = (rt.currentLevel == ENDLESS_LEVEL_INDEX);
                PopupAction ca = UIDrawCompletePopup(rt.elapsedTime, rt.moveCount, rt.hintCount, isEndless);
                switch (ca) {
                case PopupAction::REPLAY:
                    if (isEndless) {
                        g_levelIsReplay = true;
                        StartLevelByIndex(ENDLESS_LEVEL_INDEX, level, rt, orbitCam, selectedIndex);
                    } else {
                        rt.state = GameState::PLAYING;
                        ResetLevel(rt, level);
                        SelectionInit(selectedIndex);
                        SolveBFS(level, &rt);
                        AudioPlayBGM_Game();
                    }
                    AudioPlaySFX_Reset();
                    break;
                case PopupAction::NEXT_LEVEL:
                {
                    int nextIdx = isEndless ? ENDLESS_LEVEL_INDEX : std::min(ENDLESS_LEVEL_INDEX, rt.currentLevel + 1);
                    if (isEndless) g_levelIsReplay = false; // 生成全新随机种子！
                    StartLevelByIndex(nextIdx, level, rt, orbitCam, selectedIndex);
                    AudioPlaySFX_PageTurn();
                    break;
                }
                case PopupAction::BACK_TO_MENU:
                    rt.state = GameState::MAIN_MENU;
                    AudioPlayBGM_Menu();
                    AudioPlaySFX_PageTurn();
                    break;
                case PopupAction::BACK_TO_SELECT:
                    rt.state = GameState::LEVEL_SELECT;
                    AudioPlayBGM_Menu();
                    AudioPlaySFX_PageTurn();
                    break;
                default: break;
                }
            }
            break;
        }
        }

        EndDrawing();
    }

    SelectShutdown();
    MenuShutdown();
    RendererShutdown();
    PixelFontShutdown();
    AudioClose();
    SaveConfig(rt.config);
    CloseWindow();
    return 0;
}
