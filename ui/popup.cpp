#include "popup.h"

extern int LARGE;
extern int BIG;
extern int MIDDLE;
extern int SMALL;

//返回的是弹窗状态
PopupAction UIDrawPausePopup()
{
    //将后面的背景半透明化
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),MASK);

    Rectangle panel = { GetScreenWidth() / 8, GetScreenHeight() / 6,GetScreenWidth() * 3 / 4 , GetScreenHeight() * 2 / 3 };
    DrawRectangleRounded(panel, BTN_ROUND_RATE, ROUND_SEGMENTS, BG);

    // 按钮定义

    MenuButton btResume={ {panel.x + panel.width / 9, panel.y + panel.height / 4, panel.width / 3, panel.height / 4}, "RESUME",SMALL};
    MenuButton btRestart={ {panel.x + panel.width *5/ 9, panel.y + panel.height/4, panel.width / 3, panel.height / 4}, "RESTART", SMALL };
    MenuButton btBack={ {panel.x + panel.width / 9, panel.y +panel.height*3/4, panel.width/3, panel.height / 4}, "BACK TO MENu", SMALL };
    MenuButton btReturn = { {panel.x + panel.width *5/9 , panel.y+panel.height*3/4 , panel.width /3, panel.height / 4}, "BACK TO SELECT", SMALL };
    bool isResume = CheckCollisionPointRec(GetMousePosition(), btResume.rect);
    bool isRestart = CheckCollisionPointRec(GetMousePosition(), btRestart.rect);
    bool isBack = CheckCollisionPointRec(GetMousePosition(), btBack.rect);
    bool isReturn = CheckCollisionPointRec (GetMousePosition(), btReturn.rect);

    // 标题
    std::string text = "PAUSED";
    int textWidth = MeasureText(text.c_str(), BIG);
    DrawText(text.c_str(),panel.x+(panel.width - textWidth) / 2, panel.y + BIG, BIG, TEXT);

    DrawMenuButton(btResume, isResume);
    DrawMenuButton(btRestart, isRestart);
    DrawMenuButton(btBack, isBack);
    DrawMenuButton(btReturn, isReturn);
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
        if (isReturn)
        {
            state = PopupAction::BACK_TO_SELECT;
        }
    }
    return state;
}


//结算页面的状态
PopupAction UIDrawCompletePopup(float passTime, int moveCount)//计时
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    DrawRectangle(0, 0, sw, sh, MASK);
    //弹窗
    Rectangle panel = { sw / 8, sh/ 6,sw * 3 / 4 , sh * 2 / 3 };
    DrawRectangleRounded(panel, BTN_ROUND_RATE, ROUND_SEGMENTS, BG);
    std::string text = "LEVEL COMPLETE!";
    int textWidth = MeasureText(text.c_str(), BIG);
    DrawText(text.c_str(), panel.x +(panel.width- textWidth) / 2, panel.y + BIG, BIG, TEXT);

    // 显示用时步数
    char timeBuf[128], moveBuf[128];
    sprintf_s(timeBuf, "Time Used: %.2f Seconds", passTime);
    sprintf_s(moveBuf, "Total Moves: %d", moveCount);
    
    DrawText(timeBuf, panel.x+panel.width/2-MeasureText(timeBuf,MIDDLE)/2, panel.y + panel.height / 5, MIDDLE, TEXT);
    DrawText(moveBuf, panel.x+panel.width/2- MeasureText(moveBuf, MIDDLE) / 2, panel.y + panel.height / 5+1.5*MIDDLE, MIDDLE, TEXT);

    // 按钮
    MenuButton btNext{ {panel.x +panel.width/9, panel.y +panel.height*2/5, panel.width/3, panel.height/5}, "NEXT LEVEL", SMALL};
    MenuButton btReplay{ {panel.x + panel.width*5 / 9, panel.y + panel.height * 2 / 5, panel.width /3,panel.height/5}, "REPLAY",SMALL };
    MenuButton btBack{ {panel.x + panel.width /9, panel.y + panel.height * 7 / 10, panel.width/3,panel.height / 5}, "BACK TO MENU", SMALL };
    MenuButton btReturn = { {panel.x + panel.width * 5/9, panel.y + panel.height * 7 / 10, panel.width/3,panel.height / 5}, "BACK TO SELECT", SMALL};



    bool isNext = CheckCollisionPointRec(GetMousePosition(), btNext.rect);
    bool isReplay = CheckCollisionPointRec(GetMousePosition(), btReplay.rect);
    bool isBack = CheckCollisionPointRec(GetMousePosition(), btBack.rect);
    bool isReturn = CheckCollisionPointRec(GetMousePosition(), btReturn.rect);
    DrawMenuButton(btNext, isNext);
    DrawMenuButton(btReplay, isReplay);
    DrawMenuButton(btBack, isBack);
    DrawMenuButton(btReturn, isReturn);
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
        if (isReturn)
        {
            ret = PopupAction::BACK_TO_SELECT;
        }
    }

    return ret;
}