#pragma once
#include "raylib.h"
#include "../core/pipe.h"

struct RenderConfig {
    float cellSize = CELL_SIZE;
};

void SetRenderConfig(const RenderConfig& config);
void RendererInit();
void RendererShutdown();

// 更新所有管道的平滑旋转动画（每帧在主循环调用）
void UpdateBoardAnimations(LevelData& level, float dt);

// 3D 场景渲染入口（在 BeginMode3D 内调用）
void RenderBoard(const LevelData& level, const GameRuntime& rt);

// 轻量迷你预览渲染入口（供选关 3D RenderTexture 缩略图与主菜单动态立体背景调用）
void RenderBoardPreview(const LevelData& level);
