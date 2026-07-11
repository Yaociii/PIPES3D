#include "popup.h"
//返回的是状态
PopupAction UIDrawPausePopup()
{

    //将后面的背景半透明化
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),MASK);

    // 弹窗面板
 
    Rectangle panel = { GetScreenWidth() / 2 - 400, GetScreenHeight() / 2 - 350, 800, 700 };
    DrawRectangleRounded(panel, BTN_ROUND_RATE, ROUND_SEGMENTS, BG);

    // 按钮定义
    MenuButton btResume{ {panel.x + 100, panel.y + 120, 600, 150}, "RESUME GAME", BIG };
    MenuButton btRestart{ {panel.x + 100, panel.y + 300, 600, 150}, "RESTART LEVEL", BIG };
    MenuButton btBack{ {panel.x + 100, panel.y + 480, 600, 150}, "BACK TO LEVEL SELECT", BIG };

    bool isResume = CheckCollisionPointRec(GetMousePosition(), btResume.rect);
    bool isRestart = CheckCollisionPointRec(GetMousePosition(), btRestart.rect);
    bool isBack = CheckCollisionPointRec(GetMousePosition(), btBack.rect);

    // 标题
    DrawText("PAUSED", panel.x + 240, panel.y + 20, HUGE, TEXT);

    DrawMenuButton(btResume, isResume);
    DrawMenuButton(btRestart, isRestart);
    DrawMenuButton(btBack, isBack);

    PopupAction state = PopupAction::NONE;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (isResume)
        {
            state = PopupAction::RESUME;
        }
        if (isRestart)
        {
            state = PopupAction::RESTART;
        }
        if (isBack)
        {
            state = PopupAction::BACK_TO_MENU;
        }
    }
    return state;
}


//结算页面的状态
PopupAction UIDrawCompletePopup(float passTime, int moveCount)//计时
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    ///背景阴影化
    DrawRectangle(0, 0, sw, sh, MASK);
    //弹窗
    Rectangle panel = { sw / 2 - 450, sh / 2 - 400, 900, 800 };
    DrawRectangleRounded(panel, BTN_ROUND_RATE, ROUND_SEGMENTS, BG);

    DrawText("LEVEL COMPLETE!", panel.x + 120, panel.y + 30, HUGE, TEXT);

    // 显示用时步数
    char timeBuf[128], moveBuf[128];
    sprintf_s(timeBuf, "Time Used: %.2f Seconds", passTime);
    sprintf_s(moveBuf, "Total Moves: %d", moveCount);
    DrawText(timeBuf, panel.x + 150, panel.y + 180, BIG, TEXT);
    DrawText(moveBuf, panel.x + 150, panel.y + 250, BIG, TEXT);

    // 按钮
    MenuButton btNext{ {panel.x + 100, panel.y + 350, 700, 140}, "NEXT LEVEL", BIG };
    MenuButton btReplay{ {panel.x + 100, panel.y + 510, 700, 140}, "REPLAY THIS LEVEL",BIG };
    MenuButton btBack{ {panel.x + 100, panel.y + 670, 700, 140}, "BACK TO LEVEL SELECT", BIG };

    bool isNext = CheckCollisionPointRec(GetMousePosition(), btNext.rect);
    bool isReplay = CheckCollisionPointRec(GetMousePosition(), btReplay.rect);
    bool isBack = CheckCollisionPointRec(GetMousePosition(), btBack.rect);

    DrawMenuButton(btNext, isNext);
    DrawMenuButton(btReplay, isReplay);
    DrawMenuButton(btBack, isBack);

    PopupAction ret = PopupAction::NONE;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (isNext)
        {
            ret = PopupAction::NEXT_LEVEL;
        }
        if (isReplay)
        {
            ret = PopupAction::REPLAY;
        }
        if (isBack)
        {
            ret = PopupAction::BACK_TO_MENU;
        }
    }
    return ret;
}