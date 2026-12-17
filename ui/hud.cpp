#include "hud.h"
#include "i18n.h"
#include "font_manager.h"
#include <cstdio>
#include <algorithm>
#include <cmath>

HudAction DrawHUD(const LevelData& level, GameRuntime& rt)
{
    HudAction act;
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    // ===== 1. 顶部紧凑像素 HUD 栏 =====
    float topH = 60.0f;
    Rectangle topBar = { 12.0f, 10.0f, sw - 24.0f, topH };
    DrawPixelPanel(topBar, Color{ 250, 244, 232, 236 }, PX_BORDER, 3, 4);
    if (CheckCollisionPointRec(mouse, topBar)) act.mouseOverUI = true;

    // 关卡号 + 网格规格 + 水源图标
    char lvBuf[64];
    if (rt.currentLevel == ENDLESS_LEVEL_INDEX) {
        std::snprintf(lvBuf, sizeof(lvBuf), "%s (%dx%dx%d)", Tr(TextId::HUD_ENDLESS_LABEL), level.width, level.height, level.depth);
    } else {
        char numBuf[32];
        std::snprintf(numBuf, sizeof(numBuf), Tr(TextId::HUD_LEVEL_FMT), rt.currentLevel + 1);
        std::snprintf(lvBuf, sizeof(lvBuf), "%s (%dx%dx%d)", numBuf, level.width, level.height, level.depth);
    }
    DrawPixelText(lvBuf, topBar.x + 16.0f, topBar.y + 10.0f, PX_BODY, PX_TEXT);

    // 终端进度 & 多源水滴指示
    char termBuf[48];
    std::snprintf(termBuf, sizeof(termBuf), Tr(TextId::HUD_TERMS_FMT), rt.connectedTerminals, rt.totalTerminals);
    DrawPixelText(termBuf, topBar.x + 16.0f, topBar.y + 34.0f, PX_SMALL, (rt.connectedTerminals == rt.totalTerminals && !rt.hasConflict) ? PX_GREEN : PX_TEXT_MUTED);

    // 小水滴标明水源数量与颜色
    Color srcCols[3] = { PX_BLUE, PX_AMBER, PX_VIOLET };
    float dropX = topBar.x + 145.0f;
    for (int s = 0; s < level.sourceCount && s < 3; ++s) {
        DrawPixelDroplet(dropX + s * 18.0f, topBar.y + 42.0f, 2.5f, srcCols[s]);
    }

    // 中部：时间 & 步数
    char timeBuf[48], stepBuf[48];
    std::snprintf(timeBuf, sizeof(timeBuf), Tr(TextId::HUD_TIME_FMT), rt.elapsedTime);
    std::snprintf(stepBuf, sizeof(stepBuf), Tr(TextId::HUD_STEP_FMT), rt.moveCount);
    DrawPixelText(timeBuf, sw * 0.37f, topBar.y + 20.0f, PX_BODY, PX_TEXT);
    DrawPixelText(stepBuf, sw * 0.51f, topBar.y + 20.0f, PX_BODY, PX_TEXT);

    // 右侧快捷操作按钮：提示 [H]、重置 [R]、暂停 [P]
    float btnH = 38.0f;
    float btnY = topBar.y + (topBar.height - btnH) * 0.5f;
    float pauseW = 92.0f, resetW = 92.0f, hintW = 112.0f;
    float gap = 8.0f;
    float pauseX = topBar.x + topBar.width - 12.0f - pauseW;
    float resetX = pauseX - gap - resetW;
    float hintX  = resetX - gap - hintW;

    const char* hintLbl = rt.hintActive ? Tr(TextId::HUD_HINT_APPLY) : Tr(TextId::HUD_HINT_BTN);
    if (DrawPixelButton({ hintX, btnY, hintW, btnH }, hintLbl, 14.0f, rt.hintActive, PX_AMBER)) {
        act.clickedHint = true;
    }
    if (DrawPixelButton({ resetX, btnY, resetW, btnH }, Tr(TextId::HUD_RESTART), 14.0f, false, PX_BLUE)) {
        act.clickedRestart = true;
    }
    if (DrawPixelButton({ pauseX, btnY, pauseW, btnH }, Tr(TextId::HUD_PAUSE), 14.0f, false, PX_VIOLET)) {
        act.clickedPause = true;
    }

    // ===== 2. 顶部下方浮条：冲突警告 OR 提示状态提示 =====
    if (rt.hasConflict) {
        float t = (float)GetTime();
        Color warnBg = ((int)(t * 4.0f) % 2 == 0) ? PX_RED : Color{ 196, 44, 44, 255 };
        float bw = std::min(520.0f, sw * 0.65f);
        Rectangle warnR = { (sw - bw) * 0.5f, topBar.y + topBar.height + 10.0f, bw, 36.0f };
        DrawPixelPanel(warnR, warnBg, PX_BORDER, 2, 3);
        DrawPixelTextCentered(Tr(TextId::HUD_CONFLICT_WARN), warnR.x + warnR.width * 0.5f, warnR.y + 9.0f, 15.0f, WHITE);
    } else if (rt.hintActive || rt.hintToastTimer > 0.0f) {
        const char* msg = rt.hintNoneFound ? Tr(TextId::HUD_HINT_NONE) : Tr(TextId::HUD_HINT_STAGE1);
        float bw = std::min(500.0f, sw * 0.62f);
        Rectangle tipR = { (sw - bw) * 0.5f, topBar.y + topBar.height + 10.0f, bw, 34.0f };
        DrawPixelPanel(tipR, Color{ 255, 244, 206, 242 }, PX_AMBER, 2, 3);
        DrawPixelTextCentered(msg, tipR.x + tipR.width * 0.5f, tipR.y + 8.0f, 14.0f, PX_TEXT);
    }

    // ===== 3. 多层关卡右侧「层级透视切片」控制条（depth >= 2） =====
    if (level.depth >= 2) {
        float panelW = 86.0f;
        float btnSz  = 34.0f;
        float panelH = 38.0f + (level.depth + 1) * (btnSz + 6.0f) + 6.0f;
        Rectangle layerBox = { sw - panelW - 14.0f, (sh - panelH) * 0.5f, panelW, panelH };
        DrawPixelPanel(layerBox, Color{ 250, 244, 232, 236 }, PX_BORDER, 3, 4);
        if (CheckCollisionPointRec(mouse, layerBox)) act.mouseOverUI = true;

        DrawPixelTextCentered(Tr(TextId::HUD_LAYER_TITLE), layerBox.x + layerBox.width * 0.5f, layerBox.y + 10.0f, 13.0f, PX_TEXT_MUTED);

        float ly = layerBox.y + 34.0f;
        // ALL 按钮 (快捷键 0)
        bool isAll = (rt.layerFilter == -1);
        if (DrawPixelButton({ layerBox.x + 10.0f, ly, panelW - 20.0f, btnSz }, Tr(TextId::HUD_LAYER_ALL), 14.0f, isAll, PX_BLUE)) {
            if (rt.layerFilter != -1) {
                rt.layerFilter = -1;
                rt.tutRestoredAllLayers = true;
            }
        }
        ly += btnSz + 6.0f;

        // L1 ~ Ldepth 按钮（从高到低排列，贴合直觉：上层在上、下层在下）
        for (int k = level.depth - 1; k >= 0; --k) {
            char lbuf[16];
            std::snprintf(lbuf, sizeof(lbuf), "L%d", k + 1);
            bool active = (rt.layerFilter == k);
            if (DrawPixelButton({ layerBox.x + 10.0f, ly, panelW - 20.0f, btnSz }, lbuf, 15.0f, active, PX_AMBER)) {
                rt.layerFilter = k;
                rt.tutUsedLayerSlice = true;
            }
            ly += btnSz + 6.0f;
        }
    }

    // ===== 4. 底部紧凑状态栏（坐标颜色图例 + 当前键盘模式徽章 + 选中坐标） =====
    float botH = 44.0f;
    Rectangle botBar = { 12.0f, sh - botH - 10.0f, sw - 24.0f, botH };
    DrawPixelPanel(botBar, Color{ 250, 244, 232, 232 }, PX_BORDER, 3, 3);
    if (CheckCollisionPointRec(mouse, botBar)) act.mouseOverUI = true;

    // 彩色坐标轴提示 (X 红, Y 绿, Z 蓝)
    float ax = botBar.x + 14.0f;
    float ay = botBar.y + 13.0f;
    DrawPixelText("(", ax, ay, 16.0f, PX_TEXT);
    DrawPixelText("X", ax + 10.0f, ay, 16.0f, Color{ 220, 72, 66, 255 });
    DrawPixelText(",", ax + 22.0f, ay, 16.0f, PX_TEXT);
    DrawPixelText("Y", ax + 32.0f, ay, 16.0f, Color{ 44, 166, 108, 255 });
    DrawPixelText(",", ax + 44.0f, ay, 16.0f, PX_TEXT);
    DrawPixelText("Z", ax + 54.0f, ay, 16.0f, Color{ 50, 126, 224, 255 });
    DrawPixelText(")", ax + 66.0f, ay, 16.0f, PX_TEXT);

    // 若已选中管道，显示当前 (x,y,z) 位置
    if (rt.selectedCol >= 0) {
        char selBuf[32];
        std::snprintf(selBuf, sizeof(selBuf), "[%d,%d,%d]", rt.selectedCol + 1, rt.selectedLayer + 1, rt.selectedRow + 1);
        DrawPixelText(selBuf, ax + 82.0f, ay, 15.0f, PX_TEXT_MUTED);
    }

    // 中部：模式切换状态胶囊（一眼看清是在默认旋转模式还是 CapsLock 精选模式）
    const char* modeTxt = rt.precisionSelectMode ? Tr(TextId::HUD_MODE_SELECT) : Tr(TextId::HUD_MODE_ROTATE);
    Color modeBg = rt.precisionSelectMode ? PX_VIOLET : PX_CARD_ALT;
    Color modeFg = rt.precisionSelectMode ? WHITE : PX_TEXT;
    Vector2 mSz = MeasurePixelText(modeTxt, 14.0f);
    float pillW = std::min(sw * 0.55f, mSz.x + 28.0f);
    Rectangle modePill = { (sw - pillW) * 0.5f, botBar.y + 7.0f, pillW, 30.0f };
    DrawPixelBadge(modePill, modeTxt, 14.0f, modeBg, modeFg);

    // 右侧：F11 全屏小提示
    Vector2 fsSz = MeasurePixelText(Tr(TextId::HUD_FULLSCREEN), 13.0f);
    DrawPixelText(Tr(TextId::HUD_FULLSCREEN), botBar.x + botBar.width - fsSz.x - 14.0f, botBar.y + 15.0f, 13.0f, PX_TEXT_MUTED);

    return act;
}
