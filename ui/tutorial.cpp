#include "tutorial.h"
#include "ui.h"
#include "i18n.h"
#include "font_manager.h"
#include <vector>

namespace {

bool g_collapsed = false;
bool g_skipped = false;
int  g_lastLevelIdx = -1;

struct TutStep {
    TextId textId;
    bool done;
};

} // namespace

bool IsTutorialLevel(int levelIndex) {
    // 0-based: L1(0), L2(1), L5(4), L7(6), L19(18), L26(25)
    return levelIndex == 0 || levelIndex == 1 || levelIndex == 4 ||
           levelIndex == 6 || levelIndex == 18 || levelIndex == 25;
}

void TutorialOnLevelStart(int levelIndex) {
    g_lastLevelIdx = levelIndex;
    g_collapsed = false;
    g_skipped = false;
}

bool DrawTutorialOverlay(const LevelData& level, const GameRuntime& rt) {
    (void)level;
    if (!IsTutorialLevel(rt.currentLevel)) return false;
    if (g_lastLevelIdx != rt.currentLevel) {
        TutorialOnLevelStart(rt.currentLevel);
    }

    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    // 收起/跳过后在左下角留一个轻巧的「引导」重开按钮，随时可再看
    if (g_collapsed || g_skipped) {
        Rectangle reopenBtn = { 16.0f, sh - 108.0f, 92.0f, 36.0f };
        if (DrawPixelButton(reopenBtn, Tr(TextId::TUT_SHOW), PX_SMALL, false, PX_AMBER)) {
            g_collapsed = false;
            g_skipped = false;
        }
        return CheckCollisionPointRec(mouse, reopenBtn);
    }

    TextId titleId = TextId::TUT_L1_TITLE;
    std::vector<TutStep> steps;

    switch (rt.currentLevel) {
    case 0: // 第 1 关：目标 + 选管 + 旋转 + 视角
        titleId = TextId::TUT_L1_TITLE;
        steps = {
            { TextId::TUT_L1_S1, rt.tutSelectedPipe },
            { TextId::TUT_L1_S2, rt.tutRotatedPipe },
            { TextId::TUT_L1_S3, rt.tutOrbitedCam },
            { TextId::TUT_L1_S4, rt.levelCompleted || (rt.connectedTerminals == rt.totalTerminals && rt.totalTerminals > 0) }
        };
        break;
    case 1: // 第 2 关：缩放 + 平移 + 多终端
        titleId = TextId::TUT_L2_TITLE;
        steps = {
            { TextId::TUT_L2_S1, rt.tutZoomedCam },
            { TextId::TUT_L2_S2, rt.tutPannedCam },
            { TextId::TUT_L2_S3, rt.connectedTerminals >= 2 }
        };
        break;
    case 4: // 第 5 关：首个双层
        titleId = TextId::TUT_L5_TITLE;
        steps = {
            { TextId::TUT_L5_S1, rt.tutRotatedPipe },
            { TextId::TUT_L5_S2, rt.tutUsedLayerSlice },
            { TextId::TUT_L5_S3, rt.tutRestoredAllLayers }
        };
        break;
    case 6: // 第 7 关：首个 3x3x3 立体
        titleId = TextId::TUT_L7_TITLE;
        steps = {
            { TextId::TUT_L7_S1, rt.tutUsedClickThrough },
            { TextId::TUT_L7_S2, rt.tutUsedPrecisionMode },
            { TextId::TUT_L7_S3, rt.tutMovedPrecisionCursor }
        };
        break;
    case 18: // 第 19 关：双源交织教学
        titleId = TextId::TUT_L19_TITLE;
        steps = {
            { TextId::TUT_L19_S1, rt.connectedTerminals >= 1 },
            { TextId::TUT_L19_S2, !rt.hasConflict && rt.moveCount >= 2 },
            { TextId::TUT_L19_S3, rt.tutUsedHint || rt.connectedTerminals >= 2 }
        };
        break;
    case 25: // 第 26 关：三源终章教学
        titleId = TextId::TUT_L26_TITLE;
        steps = {
            { TextId::TUT_L26_S1, rt.moveCount >= 1 },
            { TextId::TUT_L26_S2, rt.tutUsedLayerSlice || rt.tutUsedHint || rt.connectedTerminals >= 2 }
        };
        break;
    default:
        return false;
    }

    int doneCount = 0;
    for (const auto& s : steps) if (s.done) doneCount++;
    bool allDone = (doneCount == (int)steps.size());

    // 卡片放置在左下角（避开顶部 HUD、底部状态栏和中间 3D 棋盘）
    float cardW = std::min(340.0f, sw * 0.34f);
    float rowH  = 34.0f;
    float cardH = 54.0f + steps.size() * rowH + (allDone ? 30.0f : 12.0f);
    Rectangle card = { 16.0f, sh - 72.0f - cardH, cardW, cardH };

    DrawPixelPanel(card, Color{ 252, 247, 236, 242 }, PX_BORDER, 3, 4);

    // 标题色带
    Color hdrCol = (rt.currentLevel == 18) ? PX_AMBER
                 : (rt.currentLevel == 25) ? PX_VIOLET
                 : PX_BLUE;
    DrawRectangle((int)card.x + 3, (int)card.y + 3, (int)card.width - 6, 34, hdrCol);
    DrawPixelTextShadow(Tr(titleId), card.x + 12.0f, card.y + 9.0f, PX_SMALL + 2.0f, WHITE, Color{ 40, 35, 30, 120 }, 1.5f);

    // 收起按钮
    Rectangle hideBtn = { card.x + card.width - 64.0f, card.y + 7.0f, 54.0f, 24.0f };
    bool hoverHide = CheckCollisionPointRec(mouse, hideBtn);
    DrawRectangleRec(hideBtn, hoverHide ? Color{ 255, 255, 255, 230 } : Color{ 255, 255, 255, 185 });
    DrawRectangleLinesEx(hideBtn, 2.0f, PX_BORDER);
    DrawPixelTextCentered(Tr(TextId::TUT_HIDE), hideBtn.x + hideBtn.width * 0.5f, hideBtn.y + 5.0f, 12.0f, PX_TEXT);
    if (hoverHide && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        g_collapsed = true;
    }

    // 逐步列出互动清单
    float curY = card.y + 46.0f;
    bool firstPendingMarked = false;
    for (size_t i = 0; i < steps.size(); ++i) {
        const auto& s = steps[i];
        bool isActive = !s.done && !firstPendingMarked;
        if (isActive) firstPendingMarked = true;

        Rectangle box = { card.x + 12.0f, curY + 3.0f, 18.0f, 18.0f };
        if (s.done) {
            DrawRectangleRec(box, PX_GREEN);
            DrawRectangleLinesEx(box, 2.0f, PX_BORDER);
            DrawPixelCheck(box.x + 1.0f, box.y + 1.0f, 16.0f, WHITE);
        } else {
            DrawRectangleRec(box, isActive ? Color{ 255, 244, 200, 255 } : PX_CARD_ALT);
            DrawRectangleLinesEx(box, 2.0f, isActive ? hdrCol : PX_BORDER);
            if (isActive) {
                DrawRectangle((int)box.x + 5, (int)box.y + 5, 8, 8, hdrCol);
            }
        }

        Color txtCol = s.done ? PX_TEXT_MUTED : (isActive ? PX_TEXT : Color{ 98, 90, 80, 255 });
        DrawPixelTextWrapped(Tr(s.textId), card.x + 38.0f, curY + 2.0f, card.width - 50.0f, 14.0f, 3.0f, txtCol);
        curY += rowH;
    }

    if (allDone) {
        DrawPixelText(Tr(TextId::TUT_DONE_MSG), card.x + 14.0f, curY + 2.0f, 14.0f, PX_GREEN);
    }

    return CheckCollisionPointRec(mouse, card);
}
