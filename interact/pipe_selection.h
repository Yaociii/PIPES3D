#pragma once
#pragma once
#include "raylib.h"
#include "raymath.h"
#include "../core/pipe.h"
#include <vector>

//caps_lock状态量
extern bool PressedCaps_lock = false;

// 初始化选中状态（3D 索引：x=col, y=row, z=layer）
void SelectionInit(Vector3& selectedIndex);

// 每帧更新：鼠标拾取、方向键移动选中光标,同时负责高亮部分显示
void SelectionUpdate(Vector3& selectedIndex, Camera3D rayCam, const LevelData& level);

// 处理管道旋转，返回是否触发了旋转（用于更新步数、重算连通性）
bool HandlePipeRotation(Vector3 selectedIndex, std::vector<int>& rotationHistory);
