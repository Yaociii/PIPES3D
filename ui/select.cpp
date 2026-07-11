#include "select.h"
#include "ui.h"
#include"menu.h"

bool DrawLevelBt(MenuButton bt, int number, int maxUnlocked, Vector2 mousePosition)
{
    float sw = GetScreenWidth();
    float sh = GetScreenHeight();
    bool isChooseBt = CheckCollisionPointRec(mousePosition, bt.rect);
    DrawMenuButton(bt, isChooseBt);
    if (number > maxUnlocked)
    {
        std::string text = "LOCKED";
        //让文字在边框位置居中
        int textWidth = MeasureText(text.c_str(), bt.Size);
        float textx = bt.rect.x + (sw / 6 - textWidth) / 2.0;
        float texty = bt.rect.y - (sh / 5) + (sw / 5 - bt.Size) / 2.0;

        DrawRectangleRounded({ bt.rect.x, bt.rect.y - (sh / 5), sw / 6, sh / 5 }, BTN_ROUND_RATE, ROUND_SEGMENTS, BT_OTHERCOLOR);
        DrawText(text.c_str(), textx, texty, bt.Size, BLACK);
        return false;
    }

    return isChooseBt && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int UIDrawLevelSelect(int maxUnlocked, bool& backClicked)
{

    backClicked = false;

    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, BG);
    std::string title = "SELECT LEVEL";
    int titleLen = MeasureText(title.c_str(), MIDDLE);
    DrawText(title.c_str(), sw / 2 - titleLen / 2, MIDDLE, MIDDLE, TEXT);

    // 返回
    MenuButton btBack = { {sw / 24, sh / 18, sw / 6, sh / 9}, "RETURN", SMALL };
    bool isBack = CheckCollisionPointRec(GetMousePosition(), btBack.rect);
    DrawMenuButton(btBack, isBack);


    int selectNumber = -1;
    float startX = sw / 12;
    float startY = sh / 7 * 3;
    float btWidth = sw / 6, btHeight = sh / 10;///按键长度的统一
    int colCount = 3;
    int totalLevel = 6;//总关卡数

    //根据循环来均分6个按键的分布位置
    //6个键
    for (int i = 0; i < totalLevel; i++)
    {
        int col = i % colCount;
        int row = i / colCount;
        float x = startX + col * btWidth * 2;
        float y = startY + row * btHeight * 5;
        char text[32];
        sprintf_s(text, "level %d", i + 1);
        MenuButton selectBt = { {x, y, btWidth, btHeight}, text, MIDDLE };

        if (DrawLevelBt(selectBt, i, maxUnlocked, GetMousePosition()))
        {
            selectNumber = i;
        }
    }

    //返回键
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isBack)
    {
        backClicked = true;
    }

    return selectNumber;
}