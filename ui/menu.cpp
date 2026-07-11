#include "menu.h"
#include "ui.h"

int UIDrawMainMenu()
{
   int sw = GetScreenWidth();
   int sh = GetScreenHeight();
    // 背景填充
    DrawRectangle(0, 0, sw, sh, BG);

    // 标题
    std::string title = "PIPES 3D";
    int titleWidth = MeasureText(title.c_str(), HUGE);
    DrawText(title.c_str(), sw / 2 - titleWidth / 2-200, 80, LARGE, TEXT);

    // 分割线
    DrawLine(sw / 2 - 400, 290, sw / 2 + 400, 290, LINE);

    std::string subTitle = "3D Brain Puzzle Game";
    int subWidth = MeasureText(subTitle.c_str(), MIDDLE);
    DrawText(subTitle.c_str(), sw / 2 - subWidth / 2, 250, MIDDLE, TEXT);

    // 菜单按钮
    MenuButton btStart={ {sw / 2 - 200, sh / 2 - 80, 400, 100}, "START GAME", BIG };
    MenuButton btSelect={ {sw / 2 - 200, sh / 2+60, 400, 100}, "Rule", BIG };
    MenuButton btQuit={ {sw / 2 - 200, sh / 2 +200, 400, 100}, "EXIT GAME", BIG };

    bool isStart = CheckCollisionPointRec(GetMousePosition(), btStart.rect);
    bool isSelect = CheckCollisionPointRec(GetMousePosition(), btSelect.rect);
    bool isQuit= CheckCollisionPointRec(GetMousePosition(), btQuit.rect);

    DrawMenuButton(btStart, isStart);
    DrawMenuButton(btSelect, isSelect);
    DrawMenuButton(btQuit, isQuit);

    // 提示
    std::string tip = "Click button to continue";
    int tipWidth = MeasureText(tip.c_str(),SMALL);
    DrawText(tip.c_str(), sw / 2 - tipWidth / 2, sh - 60, SMALL, TEXT);

    int action = 0;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (isStart)
        {
            action = 1;
        }
        if (isSelect)
        {
            action = 2;
        }
        if (isQuit)
        {
            action = 3;
        }
    }
    return action;
}