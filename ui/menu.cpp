#include "menu.h"
#include "ui.h"

void UpdateFontSizes() {
    LARGE = (int)(0.13 * GetScreenHeight());
    BIG = (int)(0.065 * GetScreenHeight());
    MIDDLE = (int)(0.052 * GetScreenHeight());
    SMALL = (int)(0.0325 * GetScreenHeight());
}


int UIDrawMainMenu()
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    // 背景填充
    DrawRectangle(0, 0, sw, sh, BG);
    // 标题
    std::string title = "PIPES 3D";
    int titleWidth = MeasureText(title.c_str(), LARGE);
    DrawText(title.c_str(), sw / 2 - titleWidth / 2, LARGE, LARGE, TEXT);
    // 分割线
    DrawLine(sw / 4, LARGE * 2.1, sw * 3 / 4, LARGE * 2.1, LINE);
    //小标题
    std::string subTitle = "3D Brain Puzzle Game";
    int subWidth = MeasureText(subTitle.c_str(), MIDDLE);
    DrawText(subTitle.c_str(), sw / 2 - subWidth / 2, LARGE * 2.3, MIDDLE, TEXT);
    int recH = LARGE * 2.3 + (sh - LARGE * 2.3) / 7;
    int recW = sw / 3;
    // 菜单按钮
    MenuButton btStart = { {recW,recH, recW,(sh - LARGE * 2.3) / 7 }, "START GAME", BIG };
    MenuButton btSelect = { {recW,recH + (sh - LARGE * 2.3) * 2 / 7, recW,(sh - LARGE * 2.3) / 7}, "Rule", BIG };
    MenuButton btQuit = { {recW, recH + (sh - LARGE * 2.3) * 4 / 7, recW,(sh - LARGE * 2.3) / 7}, "EXIT GAME", BIG };
    MenuButton btSet = { {0, 0, recW,(sh - LARGE * 2.3) / 7}, "SETTING", BIG };
    bool isStart = CheckCollisionPointRec(GetMousePosition(), btStart.rect);
    bool isRule = CheckCollisionPointRec(GetMousePosition(), btSelect.rect);
    bool isQuit = CheckCollisionPointRec(GetMousePosition(), btQuit.rect);
    bool isSet = CheckCollisionPointRec(GetMousePosition(), btSet.rect);
    DrawMenuButton(btStart, isStart);
    DrawMenuButton(btSelect, isRule);
    DrawMenuButton(btQuit, isQuit);
    DrawMenuButton(btSet, isSet);

    // 提示词
    std::string tip = "Click button to continue";
    int tipWidth = MeasureText(tip.c_str(), SMALL);
    DrawText(tip.c_str(), sw / 2 - tipWidth / 2, sh - SMALL * 2, SMALL, TEXT);

    int action = 0;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (isStart)
        {
            action = 1;
        }
        if (isRule)
        {
            action = 2;
        }
        if (isQuit)
        {
            action = 3;
        }
        if (isSet)
        {
            action = 4;
        }
    }
    return action;
}


//绘制rule界面；
void DrawRule(bool& isClicked)
{
    static bool isLoaded = false;
    static Texture2D tex = { 0 };
    //加载rule图片
    if (!isLoaded) {
        tex = LoadTexture("ui/res/rule.png");
        isLoaded = true;
    }
    float sw = GetScreenWidth();
    float sh = GetScreenHeight();

    //rule界面的渲染
    ClearBackground(BG);
    std::string Title = "RULE";
    int textWidth = MeasureText(Title.c_str(), LARGE);
        DrawText(Title.c_str(), sw / 2 - textWidth / 2, sw/20, LARGE, TEXT);
        MenuButton returnBt = { {sw / 20,sh / 15, sw /5,sh/ 15}, "Return", BIG };
        bool isReturn = CheckCollisionPointRec(GetMousePosition(), returnBt.rect);
        DrawMenuButton(returnBt, isReturn);
        DrawTexturePro(tex,{0,0,(float)tex.width,(float)tex.height}, { sw/8,sh / 6,sw*7/8,sh*3/4 },{0,0},0, WHITE);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&isReturn)
        {
            isClicked = true;
            UnloadTexture(tex);
            isLoaded = false;
        }     
}
        