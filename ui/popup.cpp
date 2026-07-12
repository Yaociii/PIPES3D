#include "popup.h"
//返回的是弹窗状态
PopupAction UIDrawPausePopup()
{
    //将后面的背景半透明化
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),MASK);

    // 弹窗面板
 
    Rectangle panel = { GetScreenWidth() / 8, GetScreenHeight() / 6,GetScreenWidth() * 3 / 4 , GetScreenHeight() * 2 / 3 };
    DrawRectangleRounded(panel, BTN_ROUND_RATE, ROUND_SEGMENTS, BT_OTHERCOLOR);

    // 按钮定义
    MenuButton btResume{ {panel.x + panel.width / 4, panel.y + panel.height / 7, panel.width / 4, panel.height / 3}, "RESUME",BIG };
    MenuButton btRestart{ {panel.x + panel.width / 4, panel.y + panel.height * 3 / 7, panel.width / 4, panel.height / 3}, "RESTART", BIG };
    MenuButton btBack{ {panel.x + panel.width / 4, panel.y + 480, panel.width *5/ 7, panel.height / 3}, "BACK TO SELECT", BIG };

    bool isResume = CheckCollisionPointRec(GetMousePosition(), btResume.rect);
    bool isRestart = CheckCollisionPointRec(GetMousePosition(), btRestart.rect);
    bool isBack = CheckCollisionPointRec(GetMousePosition(), btBack.rect);

    // 标题
    std::string text = "PAUSED";
    int textWidth = MeasureText(text.c_str(), LARGE);
    DrawText(text.c_str(),( panel.x -textWidth)/2, panel.y + LARGE, LARGE, TEXT);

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
    Rectangle panel = { GetScreenWidth() / 8, GetScreenHeight() / 6,GetScreenWidth() * 3 / 4 , GetScreenHeight() * 2 / 3 };
    DrawRectangleRounded(panel, BTN_ROUND_RATE, ROUND_SEGMENTS, BG);
    std::string text = "LEVEL COMPLETE!";
    int textWidth = MeasureText(text.c_str(), LARGE);
    DrawText(text.c_str(), (panel.x - textWidth) / 2, panel.y + LARGE, LARGE, TEXT);

    // 显示用时步数
    char timeBuf[128], moveBuf[128];
    sprintf_s(timeBuf, "Time Used: %.2f Seconds", passTime);
    sprintf_s(moveBuf, "Total Moves: %d", moveCount);


    DrawText(timeBuf, panel.x + textWidth, panel.y + 180, BIG, TEXT);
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