#include "ui_scene_init.h"

void CreateAllButtons(MenuButton& startBt, MenuButton& ruleBt, MenuButton& exitBt, MenuButton& introductionBt,
    MenuButton& page2Bt1, MenuButton& page2Bt2, MenuButton& page2Bt3, MenuButton& page2Bt4, MenuButton& page2Bt5,
 MenuButton& page2BtReturn,MenuButton& choosePose)//参数列表
{
    startBt = { Rectangle{ SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 300, 400, 200 }, "START GAME", LARGESIZE };
    ruleBt = { Rectangle{ SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2, 400, 200 }, "RULE", LARGESIZE };
    exitBt = { Rectangle{ SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 + 300, 400, 200 }, "EXIT", LARGESIZE };
    introductionBt = { Rectangle{ 0, 0, 300, 100 }, "introduction", MIDDLESIZE };
    page2Bt1 = { Rectangle{ SCREEN_WIDTH / 2 - 500, SCREEN_HEIGHT / 2 - 100, 400, 100 }, "Game 1", LARGESIZE };
    page2Bt2 = { Rectangle{ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 100, 400, 100 }, "Game 2", LARGESIZE };
    page2Bt3 = { Rectangle{ SCREEN_WIDTH / 20, SCREEN_HEIGHT / 4 * 3, 400, 100 }, "Game 3", LARGESIZE };
    page2Bt4 = { Rectangle{ SCREEN_WIDTH / 3 + 50, SCREEN_HEIGHT / 4 * 3, 400, 100 }, "Game 4", LARGESIZE };
    page2Bt5 = { Rectangle{ SCREEN_WIDTH / 3 * 2, SCREEN_HEIGHT / 4 * 3, 400, 100 }, "Game5", LARGESIZE };
    page2BtReturn = { Rectangle{ 0, 0, 300, 100 }, "RETURN", SMALLSIZE };
    choosePose= { Rectangle{ 0, 0, 300, 100 }, "RETURN", SMALLSIZE };
}