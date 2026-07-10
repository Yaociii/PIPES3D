#ifndef UI_SCENE_INIT_H
#define UI_SCENE_INIT_H
#include "ui_button.h"

//生成所有按键，用于main函数来初始化相关的按钮
void CreateAllButtons
(MenuButton& startBt, MenuButton& ruleBt, MenuButton& exitBt, MenuButton& introductionBt,MenuButton& page2Bt1, 
	MenuButton& page2Bt2, MenuButton& page2Bt3, MenuButton& page2Bt4, MenuButton& page2Bt5,MenuButton& page2BtReturn,
	MenuButton& choosePose);

#endif