#ifndef UI_BUTTON_H
#define UI_BUTTON_H
#include "ui_const.h"
#include <string>

//button
struct MenuButton
{
    Rectangle rect;
    std::string text;
    int text_size;
};


//ªÊ÷∆Button,”√”⁄scene_render‰÷»æpage
void Button(MenuButton& bt, bool isClick);

#endif

