#pragma once
#include "raylib.h"
#include "raymath.h"
#include "../core/pipe.h"
#include <vector>

// CapsLock 精选模式标志（false=默认旋转模式，true=WASD+QE/小键盘精选光标模式）
extern bool swapMode;

// 初始化选中状态（3D 索引：x=col, y=layer, z=row）
void SelectionInit(Vector3& selectedIndex);

// 每帧更新：鼠标跳过空格+穿透点击拾取、CapsLock 单击切换精选、层级透视热键 0..4
void SelectionUpdate(Vector3& selectedIndex, Camera3D rayCam, const LevelData& level, GameRuntime& rt, bool mouseBlockedByUI = false);

// 处理管道旋转（默认 WASD/方向键/小键盘 4685 旋转；精选模式下方向键仍可直接旋转）
bool HandlePipeRotation(Vector3 selectedIndex, Pipe& pipe, bool precisionMode);
