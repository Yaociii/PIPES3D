/*
#pragma once
#ifndef SELECT_H
#define SELECT_H
#include "raylib.h"
#include"ui.h"
bool DrawLevelBt( MenuButton bt, int number, int maxUnlocked, Vector2 mousePosition);

int UIDrawLevelSelect(int maxUnlocked, bool& backClicked);
//max:解锁的最大关卡
//是否返回主菜单

#endif
*/


#pragma once
#ifndef SELECT_H
#define SELECT_H
#include<vector>
#include "raylib.h"
struct MenuButton;

bool DrawLevelBt(MenuButton bt, int number, int maxUnlocked, Vector2 mousePosition, float scrollSet, float sw, float sh, const std::vector<Texture2D>& tex);
int UIDrawLevelSelect(int maxUnlocked, bool& backClicked);

#endif