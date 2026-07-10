#ifndef UI_SCENE_RENDER_H
#define UI_SCENE_RENDER_H
#include "ui_const.h"
#include "ui_scene_state.h"
#include "ui_button.h"
#include"raylib.h"
#include"ui_game.h"

void GetToPage1(GamePageState& state);

// 绘制主菜单
void Page1(GamePageState& state,MenuButton& startBt, MenuButton& ruleBt, MenuButton& exitBt, MenuButton& introductionBt);

// 绘制game页面
void Page2(GamePageState& state,  MenuButton& page2Bt1, MenuButton& page2Bt2, MenuButton& page2Bt3, MenuButton& page2Bt4, MenuButton& page2Bt5,
   MenuButton& page2BtReturn,MenuButton& ChoosePose);

// 绘制rule页面
void Rule();

// 绘制introduction
void Introduction();

#endif