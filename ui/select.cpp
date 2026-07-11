#include "select.h"
#include "ui.h"
#include"menu.h"

bool DrawLevelBt(MenuButton bt, int number, int maxUnlocked, Vector2 mousePosition)
{
    bool isChooseBt = CheckCollisionPointRec(mousePosition, bt.rect);
    if (number > maxUnlocked)
    {
        DrawRectangleRounded(bt.rect, BTN_ROUND_RATE, ROUND_SEGMENTS, TEXT);
        DrawText("LOCKED", bt.rect.x + 60, bt.rect.y + 15, BIG, WHITE);
        return false;
    }
    DrawMenuButton(bt, isChooseBt);
    return isChooseBt && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int UIDrawLevelSelect(int maxUnlocked, bool& backClicked)
{
    backClicked = false;

    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    
    DrawRectangle(0, 0, sw, sh, BG);

    DrawText("SELECT LEVEL", sw / 2 - 350, 80, LARGE,TEXT);

    // 返回
    MenuButton btBack={ {60, sh - 80, 180, 60}, "RETURN", MIDDLE };
    bool isBack = CheckCollisionPointRec(GetMousePosition(), btBack.rect);
    DrawMenuButton(btBack, isBack);


    int selectNumber = -1;
    float startX = 80;
    float startY = 200;
    float btWidth = 140, btHeight = 90;///按键长度的统一
    int colCount = 6;//每行代表关卡数
    int totalLevel = 24;//总关卡数
    //根据循环来均分6个按键的分布位置
    //6个键
    for (int i = 0; i < totalLevel; i++)
    {
        int col = i % colCount;
        int row = i / colCount;
        float x = startX + col * (btWidth + 12);
        float y = startY + row * (btHeight + 12);
        char text[32];
        sprintf_s(text, "level %d", i + 1);
        MenuButton selectBt={ {x, y, btWidth, btHeight}, text, MIDDLE };

        if (DrawLevelBt(selectBt, i, maxUnlocked, GetMousePosition()))
        {
            selectNumber= i;
        }
    }

    //返回键
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isBack)
    {
        backClicked = true;
    }

    return selectNumber;
}