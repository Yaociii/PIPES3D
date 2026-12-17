#pragma once
#include "raylib.h"
#include "../core/pipe.h"

// 返回当前关卡是否为教学引导关（L1, L2, L5, L7, L19双源, L26三源）
bool IsTutorialLevel(int levelIndex);

// 新关卡进入时重置折叠/跳过状态
void TutorialOnLevelStart(int levelIndex);

// 绘制角落交互式像素教学步骤卡片，自动检测玩家操作并打勾推进
// 返回鼠标是否悬停在教学卡片区域（用于防止穿透点击 3D 管道）
bool DrawTutorialOverlay(const LevelData& level, const GameRuntime& rt);
