#pragma once
#ifndef SELECT_H
#define SELECT_H

#include "raylib.h"
struct MenuButton;
bool DrawLevelBt(MenuButton bt, int number, int maxUnlocked, Vector2 mousePosition, float scrollSet, float sw, float sh);
int UIDrawLevelSelect(int maxUnlocked, bool& backClicked);
#endif