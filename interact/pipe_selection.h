#pragma once
#pragma once
#include "raylib.h"
#include "raymath.h"
#include <vector>

// 初始化选中状态
void SelectionInit(int& selectedIndex);

// 每帧更新：鼠标拾取、方向键移动选中光标,同时负责高亮部分显示
void SelectionUpdate(int& selectedIndex, Camera3D rayCam, Vector3 positions[], int totalBlocks, float blockSize);

// 处理管道旋转，返回是否触发了旋转（用于更新步数、重算连通性）
bool HandlePipeRotation(int selectedIndex, std::vector<int>& rotationHistory);