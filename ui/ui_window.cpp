#include "ui_window.h"

void window()
{
    // 窗口初始化
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "PIPES 3D");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
//page1
    GamePageState pageState = { 0, 0, 0};
 //创建按钮
    MenuButton startBt, ruleBt, exitBt, introductionBt;
    MenuButton page2Bt1, page2Bt2, page2Bt3, page2Bt4, page2Bt5, page2BtReturn,choosePose;
    CreateAllButtons(startBt, ruleBt, exitBt, introductionBt,page2Bt1, page2Bt2, page2Bt3, page2Bt4, page2Bt5,page2BtReturn,choosePose);

    while (!WindowShouldClose())
    {

        // 全局按键事件（ESC返回主页）
        GetToPage1(pageState);
 
        BeginDrawing();
        ClearBackground(BG_COLOR);

        // 根据页面编号渲染不同界面
        if (pageState.page1 == 0)
        {
            Page1(pageState, startBt, ruleBt, exitBt, introductionBt);
        }
        else if (pageState.page1 == 1)
        {
            Page2(pageState, page2Bt1, page2Bt2, page2Bt3, page2Bt4, page2Bt5,page2BtReturn,choosePose);
        }
        else if (pageState.page1 == 2)
        {
            Rule();
        }
        else if (pageState.page1 == 3)
        {
           Introduction();
        }
        else if (pageState.page1 == -1)
        {
            break;
        }

        EndDrawing();
    }

    CloseWindow();
}



