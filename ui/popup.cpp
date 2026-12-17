#include "popup.h"
#include "i18n.h"
#include "font_manager.h"
#include <cstdio>
#include <algorithm>

PopupAction UIDrawPausePopup()
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();

    DrawRectangle(0, 0, (int)sw, (int)sh, PX_MASK);

    float pw = std::min(520.0f, sw * 0.72f);
    float ph = std::min(430.0f, sh * 0.68f);
    Rectangle panel = { (sw - pw) * 0.5f, (sh - ph) * 0.5f, pw, ph };
    DrawPixelPanel(panel, PX_CARD, PX_BORDER, 3, 6);

    // 标题色带
    DrawRectangle((int)panel.x + 3, (int)panel.y + 3, (int)panel.width - 6, 54, PX_VIOLET);
    DrawPixelTextCentered(Tr(TextId::PAUSE_TITLE), panel.x + panel.width * 0.5f, panel.y + 14.0f, PX_H1 - 4.0f, WHITE);

    float padX = 34.0f;
    float gap = 16.0f;
    float btnW = (panel.width - padX * 2.0f - gap) * 0.5f;
    float btnH = 56.0f;
    float row1Y = panel.y + 92.0f;
    float row2Y = row1Y + btnH + 18.0f;
    float row3Y = row2Y + btnH + 18.0f;

    PopupAction act = PopupAction::NONE;
    if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
        return PopupAction::RESUME;
    }

    if (DrawPixelButton({ panel.x + padX, row1Y, btnW, btnH }, Tr(TextId::BTN_RESUME), PX_BODY, true, PX_BLUE)) {
        act = PopupAction::RESUME;
    }
    if (DrawPixelButton({ panel.x + padX + btnW + gap, row1Y, btnW, btnH }, Tr(TextId::BTN_RESTART), PX_BODY, false, PX_AMBER)) {
        act = PopupAction::RESTART;
    }
    // 中间整宽：规则与操作图鉴按钮
    if (DrawPixelButton({ panel.x + padX, row2Y, panel.width - padX * 2.0f, btnH }, Tr(TextId::BTN_RULE_BOOK), PX_BODY, false, PX_GREEN)) {
        act = PopupAction::OPEN_RULE;
    }
    if (DrawPixelButton({ panel.x + padX, row3Y, btnW, btnH }, Tr(TextId::BTN_BACK_SELECT), PX_BODY, false, PX_VIOLET)) {
        act = PopupAction::BACK_TO_SELECT;
    }
    if (DrawPixelButton({ panel.x + padX + btnW + gap, row3Y, btnW, btnH }, Tr(TextId::BTN_BACK_MENU), PX_BODY, false, PX_RED)) {
        act = PopupAction::BACK_TO_MENU;
    }

    return act;
}

PopupAction UIDrawCompletePopup(float passTime, int moveCount, int hintCount, bool isEndless)
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();

    DrawRectangle(0, 0, (int)sw, (int)sh, PX_MASK);

    float pw = std::min(560.0f, sw * 0.76f);
    float ph = std::min(460.0f, sh * 0.72f);
    Rectangle panel = { (sw - pw) * 0.5f, (sh - ph) * 0.5f, pw, ph };
    DrawPixelPanel(panel, PX_CARD, PX_BORDER, 3, 6);

    // 胜利色带
    DrawRectangle((int)panel.x + 3, (int)panel.y + 3, (int)panel.width - 6, 58, PX_GREEN);
    DrawPixelTextCentered(Tr(TextId::COMPLETE_TITLE), panel.x + panel.width * 0.5f, panel.y + 15.0f, PX_H1 - 2.0f, WHITE);

    // 统计信息卡片
    Rectangle statBox = { panel.x + 34.0f, panel.y + 80.0f, panel.width - 68.0f, 122.0f };
    DrawRectangleRec(statBox, PX_CARD_ALT);
    DrawRectangleLinesEx(statBox, 2.0f, PX_BEVEL_DARK);

    char timeBuf[96], moveBuf[96], hintBuf[96];
    std::snprintf(timeBuf, sizeof(timeBuf), Tr(TextId::COMPLETE_TIME_FMT), passTime);
    std::snprintf(moveBuf, sizeof(moveBuf), Tr(TextId::COMPLETE_MOVES_FMT), moveCount);
    std::snprintf(hintBuf, sizeof(hintBuf), Tr(TextId::COMPLETE_HINTS_FMT), hintCount);

    DrawPixelTextCentered(timeBuf, statBox.x + statBox.width * 0.5f, statBox.y + 14.0f, PX_BODY + 2.0f, PX_TEXT);
    DrawPixelTextCentered(moveBuf, statBox.x + statBox.width * 0.5f, statBox.y + 50.0f, PX_BODY + 2.0f, PX_TEXT);
    DrawPixelTextCentered(hintBuf, statBox.x + statBox.width * 0.5f, statBox.y + 86.0f, PX_BODY, PX_TEXT_MUTED);

    float padX = 34.0f;
    float gap = 16.0f;
    float btnW = (panel.width - padX * 2.0f - gap) * 0.5f;
    float btnH = 58.0f;
    float row1Y = statBox.y + statBox.height + 26.0f;
    float row2Y = row1Y + btnH + 18.0f;

    PopupAction ret = PopupAction::NONE;
    const char* nextLbl = isEndless ? Tr(TextId::BTN_NEW_RANDOM) : Tr(TextId::BTN_NEXT_LEVEL);
    if (DrawPixelButton({ panel.x + padX, row1Y, btnW, btnH }, nextLbl, PX_BODY, true, PX_BLUE)) {
        ret = PopupAction::NEXT_LEVEL;
    }
    if (DrawPixelButton({ panel.x + padX + btnW + gap, row1Y, btnW, btnH }, Tr(TextId::BTN_REPLAY), PX_BODY, false, PX_AMBER)) {
        ret = PopupAction::REPLAY;
    }
    if (DrawPixelButton({ panel.x + padX, row2Y, btnW, btnH }, Tr(TextId::BTN_BACK_SELECT), PX_BODY, false, PX_VIOLET)) {
        ret = PopupAction::BACK_TO_SELECT;
    }
    if (DrawPixelButton({ panel.x + padX + btnW + gap, row2Y, btnW, btnH }, Tr(TextId::BTN_BACK_MENU), PX_BODY, false, PX_RED)) {
        ret = PopupAction::BACK_TO_MENU;
    }

    return ret;
}
