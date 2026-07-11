#include "ui_scene_render.h"
#include <string>


//返回首页的作用
void GetToPage1(GamePageState& state)
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        state.page1 = 0;
    }
}


//首页的创建
void Page1(GamePageState& state,MenuButton& startBt, MenuButton& ruleBt, MenuButton& exitBt, MenuButton& introductionBt)
{
    Vector2 mouse=GetMousePosition();

    bool isClickStart = CheckCollisionPointRec(mouse, startBt.rect);
    bool isClickRule = CheckCollisionPointRec(mouse, ruleBt.rect);
    bool isClickExit = CheckCollisionPointRec(mouse, exitBt.rect);
    bool isClickIntroduction = CheckCollisionPointRec(mouse, introductionBt.rect);

    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
    {
        if (isClickStart)
        {
            state.page1 = 1;
            state.markTime = GetTime();
        }
        else if (isClickRule)
        {
            state.page1 = 2;
        }
        else if (isClickExit)
        {
            state.page1 = -1;
        }
        else if (isClickIntroduction)
        {
            state.page1 = 3;
        }
    }
    //标题
    std::string title = "PIPES 3D";
    int titleWidth = MeasureText(title.c_str(), LLARGESIZE);
    DrawText(title.c_str(), SCREEN_WIDTH / 2 - titleWidth / 2, 160, LLARGESIZE, TEXT_COLOR);
    //分划线
    DrawLine(SCREEN_WIDTH / 2 - 400, 400, SCREEN_WIDTH / 2 + 400, 400, LINE_COLOR);
    //副标题
    std::string subTitle = "Brain Puzzle Mini Games";
    int subWidth = MeasureText(subTitle.c_str(), MIDDLESIZE);
    DrawText(subTitle.c_str(), SCREEN_WIDTH / 2 - subWidth / 2, 350, MIDDLESIZE, TEXT_OTHERCOLOR);
    //按键
    Button(startBt, isClickStart);
    Button(ruleBt, isClickRule);
    Button(exitBt, isClickExit);
    Button(introductionBt, isClickIntroduction);

    std::string tip = "Click button";
    int tipWidth = MeasureText(tip.c_str(), SMALLSIZE);
    DrawText(tip.c_str(), SCREEN_WIDTH / 2 - tipWidth / 2-50, SCREEN_HEIGHT - 60, MIDDLESIZE, TEXT_OTHERCOLOR);
}


//选关页面的创建
void Page2
(GamePageState& state, 
    MenuButton& page2Bt1, MenuButton& page2Bt2, MenuButton& page2Bt3, MenuButton& page2Bt4, MenuButton& page2Bt5,
    MenuButton& page2BtReturn,MenuButton& choosePose)
{
    Vector2 mouse=GetMousePosition();
    double pass = GetTime() - state.markTime;
    if (pass <= loadTime)
    {
        DrawText("Game Running", SCREEN_WIDTH / 2 - 500, SCREEN_HEIGHT / 2 - 200, LLLARGESIZE, TEXT_COLOR);
        DrawText("Press ESC back to menu", SCREEN_WIDTH / 2 - 150, SCREEN_HEIGHT - 100, SMALLSIZE, TEXT_OTHERCOLOR);
    }
    else if ((pass > loadTime) && (pass <= 2 * loadTime))
    {
        DrawText("Welcome!", SCREEN_WIDTH / 2 - 300, SCREEN_HEIGHT / 2 - 100, LLLARGESIZE, TEXT_COLOR);
    }
    else
    {
        if (state.page2 == 0)
        {
            bool isChoose1 = CheckCollisionPointRec(mouse, page2Bt1.rect);
            bool isChoose2 = CheckCollisionPointRec(mouse, page2Bt2.rect);
            bool isChoose3 = CheckCollisionPointRec(mouse, page2Bt3.rect);
            bool isChoose4 = CheckCollisionPointRec(mouse, page2Bt4.rect);
            bool isChoose5 = CheckCollisionPointRec(mouse, page2Bt5.rect);
            bool isChooseReturn = CheckCollisionPointRec(mouse, page2BtReturn.rect);
                    

            std::string title = "PIPES 3D";
            int titleWidth = MeasureText(title.c_str(), LLARGESIZE);
            DrawText(title.c_str(), SCREEN_WIDTH / 2 - titleWidth / 2, 100, LLARGESIZE, TEXT_COLOR);

            DrawLine(SCREEN_WIDTH / 2 - 300, 300, SCREEN_WIDTH / 2 + 300, 300, LINE_COLOR);

            std::string subTitle = "Brain Puzzle Mini Games";
            int subWidth = MeasureText(subTitle.c_str(), MIDDLESIZE);
            DrawText(subTitle.c_str(), SCREEN_WIDTH / 2 - subWidth / 2, 250, MIDDLESIZE, TEXT_OTHERCOLOR);

            Button(page2Bt1, isChoose1);
            Button(page2Bt2, isChoose2);
            Button(page2Bt3, isChoose3);
            Button(page2Bt4, isChoose4);
            Button(page2Bt5, isChoose5);
            Button(page2BtReturn, isChooseReturn);


            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
            {
                if (isChoose1) state.page2 = 1;
                else if (isChoose2) state.page2 = 2;
                else if (isChoose3) state.page2 = 3;
                else if (isChoose4) state.page2 = 4;
                else if (isChoose5) state.page2 = 5;
            }
        }
        else if (state.page2 == 1)
        { 
            bool isChoose1 = CheckCollisionPointRec(mouse, page2Bt1.rect);
            game1(state,choosePose);

        }
        else if (state.page2 == 2)
        {
        }
        else if (state.page2 == 3)
        {
        }
        else if (state.page2 == 4)
        {
        }
        else if (state.page2 == 5)
        {

        }
    }
}
//规则页面的创建

void Rule()
{
    DrawText("Game Rule:", 20, 10, 36, TEXT_COLOR);
    DrawText("Press ESC back to menu", 210, 25, 18, TEXT_OTHERCOLOR);
}


//简介页面的创建
void Introduction()
{
    DrawText("introduction:", 20, 0, 36, TEXT_COLOR);
    DrawText("(Press ESC back to menu)", 250, 10, 20, TEXT_OTHERCOLOR);
}