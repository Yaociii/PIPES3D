#pragma once
#include "raylib.h"
#include "../core/pipe.h"
#include <vector>

// 初始化/释放体素阶梯光照着色器与基础几何网格（在 InitWindow 后调用）
void VoxelRenderInit();
void VoxelRenderShutdown();

// 绘制精致体素风管道（含平滑旋转四元数残差、法兰环、水源水晶、终端信标、选中四角括弧、层级淡化）
void DrawPipeModel(
    const Pipe& pipe,
    Vector3 worldPos,
    float cellSize,
    Color color,
    bool selected,
    int sourceNetwork,
    int terminalNetwork,
    int totalSources,
    float opacityScale = 1.0f
);

// 绘制卡关提示的目标朝向半透明发光虚影
void DrawHintGhostModel(uint8_t targetMask, Vector3 worldPos, float cellSize);
