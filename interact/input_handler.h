#pragma once

#include "raylib.h"

// 每帧开头调用，同步输入状态
void InputUpdate();

// 输入查询接口，所有模块统一调用
bool InputIsKeyDown(int key);
bool InputIsKeyPressed(int key);
bool InputIsMouseButtonDown(int button);
Vector2 InputGetMouseDelta();
float InputGetMouseWheel();