// render/renderer.h
#pragma once

#include "raylib.h"
#include "../core/pipe.h"

// 棋盘渲染配置
struct RenderConfig {
    float cellSize = 2.0f;
    float pipeRadius = 0.1f;      // 管道主体半径
    float ballRadius = 0.2f;      // 连接节点球体半径
    float layerGap = 0.3f;        // 层间垂直间距
    Color groundColor = { 40, 40, 60, 200 };
    Color gridLineColor = { 80, 80, 120, 150 };
    Color selectedOutline = { 255, 255, 255, 200 };
};

// 设置全局渲染配置（在 main.cpp 初始化阶段调用一次）
void SetRenderConfig(const RenderConfig& config);

// ★ 唯一对外渲染入口：由 main.cpp 在 BeginMode3D 内部调用
void RenderBoard(const LevelData& level, const GameRuntime& rt);