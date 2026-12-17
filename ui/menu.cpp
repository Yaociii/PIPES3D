#include "menu.h"
#include "ui.h"
#include "i18n.h"
#include "font_manager.h"
#include "settings.h"
#include "../render/board_visual.h"
#include "../render/renderer.h"
#include "../render/water_effect.h"
#include "../level/random_level_generator.h"
#include "../core/bfs_solver.h"
#include <cmath>
#include <algorithm>

namespace {

LevelData g_menuShowcase;
bool g_showcaseReady = false;

void EnsureShowcaseDiorama() {
    if (g_showcaseReady) return;
    // 在主菜单背景生成一个精致的 3x3x2 双源体素微缩模型并设为已连通发光状态，缓慢旋转展示！
    g_menuShowcase = GenerateCustomLevel(3, 3, 2, 0.15f, 2, 20260808u, "Diorama");
    for (int l = 0; l < g_menuShowcase.depth; ++l) {
        for (int r = 0; r < g_menuShowcase.height; ++r) {
            for (int c = 0; c < g_menuShowcase.width; ++c) {
                Pipe& p = g_menuShowcase.cells[l][r][c];
                if (isPipe(p.type) && p.solutionMask != 0) {
                    p.rotationHistory = FindShortestRotationOps(p.type, {}, p.solutionMask);
                }
            }
        }
    }
    SolveBFS(g_menuShowcase, nullptr);
    g_showcaseReady = true;
}

} // namespace

void UpdateFontSizes() {
    float sh = static_cast<float>(GetScreenHeight());
    // 取清晰整数像素阶梯
    PX_TITLE = std::max(48.0f, std::round(sh * 0.088f / 12.0f) * 12.0f);
    PX_H1    = std::max(30.0f, std::round(sh * 0.048f / 6.0f) * 6.0f);
    PX_H2    = std::max(22.0f, std::round(sh * 0.032f / 6.0f) * 6.0f);
    PX_BODY  = std::max(16.0f, std::round(sh * 0.024f / 2.0f) * 2.0f);
    PX_SMALL = std::max(13.0f, std::round(sh * 0.019f));

    LARGE  = (int)PX_TITLE;
    BIG    = (int)PX_H1;
    MIDDLE = (int)PX_H2;
    SMALL  = (int)PX_BODY;
}

void MenuShutdown() {
    g_showcaseReady = false;
}

int UIDrawMainMenu(GameConfig& config)
{
    EnsureShowcaseDiorama();

    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();

    // 1. 暖色系像素渐变背景
    DrawCozyBackdrop();

    // 2. 背景右侧缓慢旋转的 3D 体素管道微缩展示台！
    if (!g_menuShowcase.cells.empty()) {
        float t = (float)GetTime();
        Camera3D cam = { 0 };
        float angle = t * 0.35f;
        cam.target = { -2.2f, 1.8f, 0.0f }; // 将立体微缩台偏置到画面右侧平衡构图
        cam.position = {
            cam.target.x + std::sinf(angle) * 12.2f,
            cam.target.y + 6.8f,
            cam.target.z + std::cosf(angle) * 12.2f
        };
        cam.up = { 0, 1, 0 };
        cam.fovy = 42.0f;
        cam.projection = CAMERA_PERSPECTIVE;

        BeginMode3D(cam);
        RenderBoardPreview(g_menuShowcase);
        EndMode3D();
    }

    // 左侧轻柔暖色遮罩，保证按钮与标题绝对清晰
    DrawRectangleGradientH(0, 0, (int)(sw * 0.62f), (int)sh, Color{ 252, 247, 236, 232 }, Color{ 252, 247, 236, 0 });

    // 3. 右上角快捷三语切换胶囊（中文 | EN | 日本語）
    const char* langLabels[3] = { Tr(TextId::LANG_ZH), Tr(TextId::LANG_EN), Tr(TextId::LANG_JA) };
    float pillW = 66.0f;
    float pillH = 34.0f;
    float pillGap = 6.0f;
    float totalLangW = pillW * 3 + pillGap * 2;
    float langStartX = sw - totalLangW - 24.0f;
    float langY = 20.0f;

    for (int i = 0; i < 3; ++i) {
        Rectangle lr = { langStartX + i * (pillW + pillGap), langY, pillW, pillH };
        bool active = (config.language == i);
        if (DrawPixelButton(lr, langLabels[i], 15.0f, active, PX_BLUE)) {
            if (config.language != i) {
                config.language = i;
                SetLanguage(static_cast<Language>(i));
                PixelFontReloadForLanguage(static_cast<Language>(i));
                SaveConfig(config);
            }
        }
    }

    // 4. 左侧像素大标题与三色水滴装饰
    float leftX = sw * 0.08f;
    float titleY = sh * 0.14f;

    // 顶部三色水源装饰小水滴
    DrawPixelDroplet(leftX + 14, titleY - 18, 4.0f, PX_BLUE);
    DrawPixelDroplet(leftX + 44, titleY - 18, 4.0f, PX_AMBER);
    DrawPixelDroplet(leftX + 74, titleY - 18, 4.0f, PX_VIOLET);

    DrawPixelTextShadow(Tr(TextId::GAME_TITLE), leftX, titleY, PX_TITLE, PX_TEXT, Color{ 204, 186, 160, 255 }, 4.0f);
    // 彩色像素分割条
    float barY = titleY + PX_TITLE + 8.0f;
    DrawRectangle((int)leftX,       (int)barY, 120, 6, PX_BLUE);
    DrawRectangle((int)leftX + 126, (int)barY,  64, 6, PX_AMBER);
    DrawRectangle((int)leftX + 196, (int)barY,  40, 6, PX_VIOLET);

    DrawPixelText(Tr(TextId::GAME_SUBTITLE), leftX, barY + 18.0f, PX_H2, PX_TEXT_MUTED);

    // 5. 像素主菜单按钮列
    float btnW = std::min(300.0f, sw * 0.32f);
    float btnH = std::max(54.0f, sh * 0.075f);
    float btnGap = 18.0f;
    float btnStartY = barY + 72.0f;

    int action = 0;
    if (DrawPixelButton({ leftX, btnStartY, btnW, btnH }, Tr(TextId::BTN_START), PX_H2, true, PX_BLUE)) {
        action = 1;
    }
    if (DrawPixelButton({ leftX, btnStartY + (btnH + btnGap) * 1, btnW, btnH }, Tr(TextId::BTN_RULE), PX_H2, false, PX_AMBER)) {
        action = 2;
    }
    if (DrawPixelButton({ leftX, btnStartY + (btnH + btnGap) * 2, btnW, btnH }, Tr(TextId::BTN_SETTINGS), PX_H2, false, PX_VIOLET)) {
        action = 4;
    }
    if (DrawPixelButton({ leftX, btnStartY + (btnH + btnGap) * 3, btnW, btnH }, Tr(TextId::BTN_QUIT), PX_H2, false, PX_RED)) {
        action = 3;
    }

    // 底部提示栏
    DrawPixelText(Tr(TextId::MENU_TIP), leftX, sh - 36.0f, PX_SMALL + 1.0f, PX_TEXT_MUTED);

    return action;
}

// 原生三语规则与操作图鉴页面（彻底替代旧静态图片 rule.png）
void DrawRule(bool& isClicked)
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();

    DrawCozyBackdrop();

    // 顶部返回按钮与标题
    Rectangle retBtn = { 28.0f, 22.0f, 130.0f, 46.0f };
    if (DrawPixelButton(retBtn, Tr(TextId::BTN_RETURN), PX_BODY, false, PX_AMBER) || IsKeyPressed(KEY_ESCAPE)) {
        isClicked = true;
    }

    DrawPixelTextCentered(Tr(TextId::RULE_TITLE), sw * 0.5f, 26.0f, PX_H1, PX_TEXT);

    float pad = 28.0f;
    float topY = 88.0f;
    float availH = sh - topY - 26.0f;
    float leftW = (sw - pad * 3) * 0.44f;
    float rightW = (sw - pad * 3) * 0.56f;

    // 左栏：游戏目标与多源图鉴
    Rectangle leftCard = { pad, topY, leftW, availH };
    DrawPixelPanel(leftCard, PX_CARD, PX_BORDER, 3, 5);

    DrawRectangle((int)leftCard.x + 3, (int)leftCard.y + 3, (int)leftCard.width - 6, 40, PX_BLUE);
    DrawPixelTextShadow(Tr(TextId::RULE_SEC_GOAL), leftCard.x + 16.0f, leftCard.y + 11.0f, PX_BODY + 2.0f, WHITE, Color{ 35, 35, 45, 110 }, 1.5f);

    float cy = leftCard.y + 56.0f;
    float textW = leftCard.width - 32.0f;
    cy = DrawPixelTextWrapped(Tr(TextId::RULE_GOAL_1), leftCard.x + 16.0f, cy, textW, PX_BODY - 1.0f, 6.0f, PX_TEXT) + 10.0f;
    cy = DrawPixelTextWrapped(Tr(TextId::RULE_GOAL_2), leftCard.x + 16.0f, cy, textW, PX_BODY - 2.0f, 6.0f, PX_TEXT_MUTED) + 10.0f;
    cy = DrawPixelTextWrapped(Tr(TextId::RULE_GOAL_3), leftCard.x + 16.0f, cy, textW, PX_BODY - 1.0f, 6.0f, PX_RED) + 18.0f;

    // 彩色图例区
    struct LegendRow {
        Color c1, c2, c3;
        bool multi;
        TextId label;
    };
    const LegendRow legends[4] = {
        { PX_BLUE, PX_AMBER, PX_VIOLET, true,  TextId::RULE_LEGEND_SRC },
        { PX_GOLD, PX_AMBER, PX_VIOLET, true,  TextId::RULE_LEGEND_TERM },
        { PX_BLUE, PX_BLUE,  PX_BLUE,   false, TextId::RULE_LEGEND_WATER },
        { PX_RED,  PX_RED,   PX_RED,    false, TextId::RULE_LEGEND_CONFLICT }
    };

    for (int i = 0; i < 4; ++i) {
        if (cy + 42.0f > leftCard.y + leftCard.height - 10.0f) break;
        Rectangle rowBox = { leftCard.x + 16.0f, cy, leftCard.width - 32.0f, 40.0f };
        DrawRectangleRec(rowBox, PX_CARD_ALT);
        DrawRectangleLinesEx(rowBox, 2.0f, PX_BEVEL_DARK);

        if (legends[i].multi) {
            DrawPixelDroplet(rowBox.x + 18.0f, rowBox.y + 20.0f, 3.0f, legends[i].c1);
            DrawPixelDroplet(rowBox.x + 36.0f, rowBox.y + 20.0f, 3.0f, legends[i].c2);
            DrawPixelDroplet(rowBox.x + 54.0f, rowBox.y + 20.0f, 3.0f, legends[i].c3);
            DrawPixelText(Tr(legends[i].label), rowBox.x + 72.0f, rowBox.y + 11.0f, PX_SMALL + 2.0f, PX_TEXT);
        } else {
            DrawRectangle((int)rowBox.x + 14, (int)rowBox.y + 11, 44, 18, legends[i].c1);
            DrawRectangleLinesEx({ rowBox.x + 14.0f, rowBox.y + 11.0f, 44.0f, 18.0f }, 2.0f, PX_BORDER);
            DrawPixelText(Tr(legends[i].label), rowBox.x + 72.0f, rowBox.y + 11.0f, PX_SMALL + 2.0f, PX_TEXT);
        }
        cy += 48.0f;
    }

    // 右栏：操作方式全览
    Rectangle rightCard = { pad * 2 + leftW, topY, rightW, availH };
    DrawPixelPanel(rightCard, PX_CARD, PX_BORDER, 3, 5);

    DrawRectangle((int)rightCard.x + 3, (int)rightCard.y + 3, (int)rightCard.width - 6, 40, PX_AMBER);
    DrawPixelTextShadow(Tr(TextId::RULE_SEC_CTRL), rightCard.x + 16.0f, rightCard.y + 11.0f, PX_BODY + 2.0f, WHITE, Color{ 45, 30, 20, 110 }, 1.5f);

    struct CtrlRow {
        const char* badge;
        Color badgeCol;
        TextId desc;
    };
    const CtrlRow ctrls[7] = {
        { "MOUSE", PX_BLUE,   TextId::RULE_CTRL_MOUSE_CAM },
        { "PICK",  PX_GREEN,  TextId::RULE_CTRL_MOUSE_PICK },
        { "WASD",  PX_AMBER,  TextId::RULE_CTRL_ROTATE },
        { "CAPS",  PX_VIOLET, TextId::RULE_CTRL_CAPS },
        { "0 - 4", PX_BLUE,   TextId::RULE_CTRL_LAYER },
        { "HINT",  PX_GOLD,   TextId::RULE_CTRL_HINT },
        { "KEYS",  PX_BORDER, TextId::RULE_CTRL_MISC }
    };

    float ry = rightCard.y + 54.0f;
    float rowSpace = (availH - 68.0f) / 7.0f;
    for (int i = 0; i < 7; ++i) {
        Rectangle rbox = { rightCard.x + 14.0f, ry, rightCard.width - 28.0f, std::max(50.0f, rowSpace - 8.0f) };
        DrawRectangleRec(rbox, (i % 2 == 0) ? PX_CARD_ALT : Color{ 246, 239, 224, 255 });
        DrawRectangleLinesEx(rbox, 2.0f, PX_BEVEL_DARK);

        Rectangle tag = { rbox.x + 10.0f, rbox.y + (rbox.height - 28.0f) * 0.5f, 70.0f, 28.0f };
        Color fg = (ctrls[i].badgeCol.r == PX_GOLD.r && ctrls[i].badgeCol.g == PX_GOLD.g) ? PX_TEXT : WHITE;
        DrawPixelBadge(tag, ctrls[i].badge, 13.0f, ctrls[i].badgeCol, fg);

        DrawPixelTextWrapped(
            Tr(ctrls[i].desc),
            tag.x + tag.width + 14.0f,
            rbox.y + 10.0f,
            rbox.width - tag.width - 34.0f,
            PX_SMALL + 2.0f,
            4.0f,
            PX_TEXT
        );
        ry += rowSpace;
    }
}
