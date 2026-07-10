#include "ui_button.h"

void Button(MenuButton& bt, bool isClick)
{
    Color btColor = isClick ? BT_MOUSE_COLOR : BT_COLOR;
    DrawRectangleRounded(bt.rect, BTN_ROUND, ROUND_SEG_COUNT, btColor);

    int textWidth = MeasureText(bt.text.c_str(), bt.text_size);
    int textX = bt.rect.x + (bt.rect.width / 2) - (textWidth / 2);
    int textY = bt.rect.y + (bt.rect.height / 2) - bt.text_size / 2;
    DrawText(bt.text.c_str(), textX, textY, bt.text_size, TEXT_COLOR);//把文字位置居中
}