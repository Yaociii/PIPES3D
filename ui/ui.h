#pragma once
#include <cstdio>
#include <string>
#include"raylib.h"

//颜色
const Color BG = { 248, 245, 242, 255 };
const Color TIYTTLE = { 55, 55, 55, 255 };
const Color TEXT = { 135, 135, 135, 255 };
const Color BT = { 232, 228, 224, 255 };
 const Color BT_OTHERCOLOR = { 215, 209, 203, 255 };
const Color LINE= { 170, 165, 160, 100 };
const Color MASK= { 0, 0, 0, 160 };

// 圆角参数（用于绘制矩形边框）
const float BTN_ROUND_RATE = 0.12;
const int ROUND_SEGMENTS = 12;

// 字体大小
inline int LARGE;
inline int BIG;
inline int MIDDLE;
inline int SMALL;
//实时更新字体大小
void UpdateFontSizes();

//按键结构体//包括边框文字大小
struct MenuButton
{
    Rectangle rect;
    std::string text;
    int Size;//大小
};
//绘制BUTTON并居中文字
inline void DrawMenuButton(MenuButton& bt, bool isChoose)
{
    Color color= isChoose ? BT_OTHERCOLOR :BT;
    DrawRectangleRounded(bt.rect, BTN_ROUND_RATE, ROUND_SEGMENTS, color);
    //让文字在边框位置居中
    int textWidth = MeasureText(bt.text.c_str(), bt.Size);
    float textx = bt.rect.x + (bt.rect.width - textWidth) / 2.0;
    float texty = bt.rect.y + (bt.rect.height - bt.Size) / 2.0;
    DrawText(bt.text.c_str(), textx, texty, bt.Size, TEXT);
}

