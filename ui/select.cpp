#include "select.h"
#include "ui.h"
#include "menu.h"
#include <cstdio>

// 滚动速度；
static float scrollV = 0.0;

const float SCROLL_WIDTH = 0.014;
// 总关卡数量10关
const int TOTAL_LEVEL = 10;

bool DrawLevelBt(MenuButton bt, int number, int maxUnlocked, Vector2 mousePosition, float scrollSet, float sw, float sh,const std::vector<Texture2D>& tex)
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
        
        if (number == TOTAL_LEVEL - 1)
        {
            std::string text2 = "? ? ?";
            int text2Width = MeasureText(text2.c_str(), bt.Size);
            float textx = realRect.x + (btW - text2Width) / 2;
            float texty = realRect.y - btH + (btH - bt.Size) / 2;
            DrawRectangleRounded({ realRect.x, realRect.y - btH, btW, btH }, BTN_ROUND_RATE, ROUND_SEGMENTS, BT_OTHERCOLOR);
            DrawText(text2.c_str(), textx, texty, bt.Size, BLACK);
        }
        else
        {
            DrawTexturePro(tex[number], { 0,0,(float)tex[number].width,(float)tex[number].height }, { realRect.x, realRect.y - btH, btW, btH }, { 0,0 }, 0, WHITE);
        }
    }
    return isChooseBt && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}


int UIDrawLevelSelect(int maxUnlocked, bool& backClicked)
{
    backClicked = false;

    //加载图片
    static bool isLoaded = false;
    static std::vector<Texture2D> texPool(TOTAL_LEVEL, Texture2D{});
    if (!isLoaded) {
        char buffer[128];
        for (int i = 0; i < TOTAL_LEVEL; i++)
        {
            sprintf_s(buffer, "ui/res/Level%d.png", i+1);
            texPool[i] = LoadTexture(buffer);
        }
        isLoaded = true;
    }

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

        if (DrawLevelBt(selectBt, i, maxUnlocked, mousePos, scrollV, sw, sh,texPool))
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
    if (selectNumber != -1 || backClicked ) {
        for (auto& tex : texPool) {
            if (tex.id != 0) {
                UnloadTexture(tex);
                tex = Texture2D{};
            }
            isLoaded = false;
        }
    }
    return selectNumber;
}