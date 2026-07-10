// render/renderer.h
#pragma once

#include "raylib.h"
#include "../core/pipe.h"

// 棋盘渲染配置
struct RenderConfig {
    float cellSize = CELL_SIZE;
    float pipeRadius = CELL_SIZE*0.05;      // 管道主体半径
    float ballRadius = CELL_SIZE*01;      // 连接节点球体半径
};

// 设置全局渲染配置（在 main.cpp 初始化阶段调用一次）
void SetRenderConfig(const RenderConfig& config);

// ★ 唯一对外渲染入口：由 main.cpp 在 BeginMode3D 内部调用
void RenderBoard(const LevelData& level, const GameRuntime& rt);