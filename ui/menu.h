#pragma once
#include "raylib.h"
#include "../core/pipe.h"

// 返回：0=无动作, 1=进入选关, 2=打开规则图鉴, 3=退出游戏, 4=进入设置
int UIDrawMainMenu(GameConfig& config);

// 绘制原生多语言规则与操作图鉴页面（彻底替代旧 rule.png）
void DrawRule(bool& isClicked);

// 释放主菜单 3D 装饰资源
void MenuShutdown();
