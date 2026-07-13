/*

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
    int colCount = 6;//总关卡数
    int totalLevel = 24;
    //根据循环来均分6个按键的分布位置
    //6个键
    for (int i = 0; i < totalLevel; i++)
    {
        int col = i % colCount;
        int row = i / colCount;
        float x = startX + col * (btWidth + 12);
        float y = startY + row * (btHeight + 12);
        char text[32];
        sprintf_s(text, "game %d", i + 1);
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
*/
/*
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
    DrawText(title.c_str(), sw / 2 - titleLen / 2,MIDDLE, MIDDLE, TEXT);

    // 返回
    MenuButton btBack = { {sw / 24, sh / 18, sw / 6, sh / 9}, "RETURN", SMALL};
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
*/



#include "select.h"
#include "ui.h"
#include "menu.h"
#include <cstdio>


extern int LARGE;
extern int BIG;
extern int MIDDLE;
extern int SMALL;

// 滚动速度；
static float scrollV = 0.0;

const float SCROLL_WIDTH = 0.014;
// 总关卡数量10关
const int TOTAL_LEVEL = 10;

bool DrawLevelBt(MenuButton bt, int number, int maxUnlocked, Vector2 mousePosition, float scrollSet, float sw, float sh,Texture2D* text)
{
    //scollset用于就是来和布局上的矩形相减从而得到屏幕当中的位置；
    Rectangle realRect = {bt.rect.x,bt.rect.y - scrollSet,bt.rect.width, bt.rect.height};
    bool isChooseBt = CheckCollisionPointRec(mousePosition, realRect);
    MenuButton tempBt = bt;
    tempBt.rect = realRect;
    DrawMenuButton(tempBt, isChooseBt);

    if (number > maxUnlocked)
    {
        std::string text = "LOCKED";
        int textWidth = MeasureText(text.c_str(), bt.Size);
        float btW = sw / 6;
        float btH = sh / 5;
        float textx = realRect.x + (btW - textWidth) / 2;
        float texty = realRect.y - btH + (btH - bt.Size) / 2;
        DrawRectangleRounded({ realRect.x, realRect.y - btH, btW, btH }, BTN_ROUND_RATE, ROUND_SEGMENTS, BT_OTHERCOLOR);
        DrawText(text.c_str(), textx, texty, bt.Size, BLACK);
        return false;
    }
    else
    {
        float btW = sw / 6;
        float btH = sh / 5;
        DrawTexturePro(text[number], { 0,0,(float)text[number].width,(float)text[number].height }, { realRect.x, realRect.y - btH, btW, btH }, { 0,0 }, 0, WHITE);
    }
    return isChooseBt && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}


int UIDrawLevelSelect(int maxUnlocked, bool& backClicked,Texture2D *text)
{
    backClicked = false;

    // 获取实时屏幕宽高，全程用sw/sh做比例适配窗口缩放
    float sw = GetScreenWidth();
    float sh = GetScreenHeight();
    Vector2 mousePos = GetMousePosition();

    // 全屏背景填充
    DrawRectangle(0, 0, sw, sh, BG);

    std::string title = "SELECT LEVEL";
    int titleLen = MeasureText(title.c_str(), MIDDLE);
    float titleY = sh / 18;
    DrawText(title.c_str(), sw / 2 - titleLen / 2, titleY, MIDDLE, TEXT);

    // 返回按钮
    MenuButton btReturn= { {sw / 24, sh / 18, sw / 6,sh / 9}, "RETURN", SMALL };
    bool isBack = CheckCollisionPointRec(mousePos, btReturn.rect);
    DrawMenuButton(btReturn, isBack);
    //10个关卡,绘制每个关卡的页面
    int selectNumber = -1;
    float startX = sw / 12;
    float startY = sh *3/ 7;
    float btWidth = sw / 6;
    float btHeight = sh / 10;
    int colCount = 3;

    // 滚轮滚动控制
    float wheelMove = GetMouseWheelMove();//滚动方向
    scrollV -= wheelMove * sh * 0.035;//滚动的速度；

    // 计算所有关卡占用总高度
    int totalRow = (TOTAL_LEVEL + colCount - 1) / colCount;//列数
    float gap = btHeight * 4.5;//每一列所占的空间
    float totalHeight = totalRow * gap;
    // 可视高度
    float viewHeight = sh * 0.55;
    // 限制边界
    float maxScroll = totalHeight - viewHeight;
    if (scrollV < 0)
    {
        scrollV = 0;
    }
    if (scrollV > maxScroll)
    {
        scrollV = maxScroll;
    }

    //BeginScissorMode:（查询到的函数）可以使标题不被遮住；
    Rectangle viewClip = {startX ,startY-0.25*sh ,sw - startX-0.02*sw ,1.25*sh-startY };//可以看见的区域
    BeginScissorMode(viewClip.x, viewClip.y, viewClip.width, viewClip.height);
    // 循环绘制10个关卡按钮
    for (int i = 0; i < TOTAL_LEVEL; i++)
    {
        int col = i % colCount;
        int row = i / colCount;
        float x = startX + col * btWidth * 2;
        float y = startY + row * gap;
        char text[32];
        sprintf_s(text, "level %d", i + 1);
        MenuButton selectBt = { {x, y, btWidth, btHeight}, text, MIDDLE };

        if (DrawLevelBt(selectBt, i, maxUnlocked, mousePos, scrollV, sw, sh))
        {
            selectNumber = i;
        }
    }
    EndScissorMode();

    // 滚动条
    float scrollW = sw * SCROLL_WIDTH;
    Rectangle scroll = {viewClip.x + viewClip.width-0.02*sw ,viewClip.y,scrollW, viewClip.height};

    DrawRectangleRounded(scroll, 0.4f, 6, LIGHTGRAY);
    float sliderH = viewHeight / totalHeight * viewHeight;
    float sliderY = scroll.y;
    if (maxScroll > 0)
    {
        sliderY += (scrollV / maxScroll) * (viewClip.height - sliderH);
    }
    Rectangle sliderRect = { scroll.x, sliderY, scrollW, sliderH };
    DrawRectangleRounded(sliderRect, 0.4, 6, GRAY);

    // 返回按钮点击判定，切换页面重置滚动位置
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isBack)
    {
        backClicked = true;
        scrollV = 0;
    }
    return selectNumber;
}