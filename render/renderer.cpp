#include "renderer.h"
#include "board_visual.h"
#include "pipe_model.h"
#include "water_effect.h"
#include "raymath.h"
#include <cmath>

static RenderConfig g_config;

void SetRenderConfig(const RenderConfig& config) {
    g_config = config;
}

void RendererInit() {
    VoxelRenderInit();
}

void RendererShutdown() {
    VoxelRenderShutdown();
}

void UpdateBoardAnimations(LevelData& level, float dt) {
    // 约 0.14 秒弹性收敛，手感干脆利落
    const float speed = 16.0f;
    float alpha = 1.0f - std::expf(-speed * dt);
    if (alpha > 1.0f) alpha = 1.0f;

    Quaternion identity = QuaternionIdentity();

    for (int l = 0; l < level.depth; ++l) {
        for (int r = 0; r < level.height; ++r) {
            for (int c = 0; c < level.width; ++c) {
                Pipe& p = level.cells[l][r][c];
                if (p.animProgress >= 1.0f) continue;

                Quaternion cur = { p.animQuat[0], p.animQuat[1], p.animQuat[2], p.animQuat[3] };
                Quaternion next = QuaternionSlerp(cur, identity, alpha);
                float dot = std::fabs(next.w);
                if (dot > 0.9995f) {
                    p.animQuat[0] = p.animQuat[1] = p.animQuat[2] = 0.0f;
                    p.animQuat[3] = 1.0f;
                    p.animProgress = 1.0f;
                } else {
                    p.animQuat[0] = next.x;
                    p.animQuat[1] = next.y;
                    p.animQuat[2] = next.z;
                    p.animQuat[3] = next.w;
                    p.animProgress = std::min(0.99f, p.animProgress + dt * 7.0f);
                }
            }
        }
    }
}

void RenderBoard(const LevelData& level, const GameRuntime& rt) {
    int width  = level.width;
    int height = level.height;
    int depth  = level.depth;
    float cellSize = g_config.cellSize;

    // 1. 体素底座 + 分层网格 + 坐标轴
    DrawBoardBase(width, height, depth, cellSize, rt.layerFilter);

    float offsetX = -width  * cellSize * 0.5f;
    float offsetZ = -height * cellSize * 0.5f;

    // 2. 先绘制实心层（<= layerFilter 或全部）
    for (int layer = 0; layer < depth; layer++) {
        if (rt.layerFilter >= 0 && layer > rt.layerFilter) continue;

        float opacity = 1.0f;
        if (rt.layerFilter >= 0 && layer < rt.layerFilter) {
            opacity = 0.86f; // 下层略柔和，突出当前切片层
        }

        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                const Pipe& pipe = level.cells[layer][row][col];
                Vector3 worldPos = {
                    offsetX + (col + 0.5f) * cellSize,
                    (layer + 0.5f) * cellSize,
                    offsetZ + (row + 0.5f) * cellSize
                };

                int srcNet  = level.getSourceNetworkAt(layer, row, col);
                int termNet = level.getTerminalNetworkAt(layer, row, col);
                bool selected = (rt.selectedLayer == layer &&
                                 rt.selectedRow   == row &&
                                 rt.selectedCol   == col);

                Color color = GetPipeDisplayColor(pipe, selected, srcNet, termNet);
                DrawPipeModel(pipe, worldPos, cellSize, color, selected, srcNet, termNet, level.sourceCount, opacity);
            }
        }
    }

    // 3. 后绘制半透明上层（层级透视开启时，防止遮挡深度缓冲）
    if (rt.layerFilter >= 0) {
        for (int layer = rt.layerFilter + 1; layer < depth; layer++) {
            for (int row = 0; row < height; row++) {
                for (int col = 0; col < width; col++) {
                    const Pipe& pipe = level.cells[layer][row][col];
                    if (!isPipe(pipe.type)) continue;
                    Vector3 worldPos = {
                        offsetX + (col + 0.5f) * cellSize,
                        (layer + 0.5f) * cellSize,
                        offsetZ + (row + 0.5f) * cellSize
                    };
                    int srcNet  = level.getSourceNetworkAt(layer, row, col);
                    int termNet = level.getTerminalNetworkAt(layer, row, col);
                    Color color = GetPipeDisplayColor(pipe, false, srcNet, termNet);
                    DrawPipeModel(pipe, worldPos, cellSize, color, false, srcNet, termNet, level.sourceCount, 0.14f);
                }
            }
        }
    }

    // 4. 绘制卡关提示的目标方向发光虚影
    if (rt.hintActive &&
        rt.hintPos.layer >= 0 && rt.hintPos.layer < depth &&
        rt.hintPos.row   >= 0 && rt.hintPos.row   < height &&
        rt.hintPos.col   >= 0 && rt.hintPos.col   < width) {
        Vector3 hintWorld = {
            offsetX + (rt.hintPos.col + 0.5f) * cellSize,
            (rt.hintPos.layer + 0.5f) * cellSize,
            offsetZ + (rt.hintPos.row + 0.5f) * cellSize
        };
        DrawHintGhostModel(rt.hintTargetMask, hintWorld, cellSize);
    }
}

void RenderBoardPreview(const LevelData& level) {
    int width  = level.width;
    int height = level.height;
    int depth  = level.depth;
    float cellSize = g_config.cellSize;

    // 轻量底座托盘
    float boardW = width * cellSize;
    float boardH = height * cellSize;
    DrawCube({ 0.0f, -0.14f, 0.0f }, boardW + 0.4f, 0.24f, boardH + 0.4f, Color{ 222, 208, 184, 255 });

    float offsetX = -boardW * 0.5f;
    float offsetZ = -boardH * 0.5f;

    for (int layer = 0; layer < depth; layer++) {
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                const Pipe& pipe = level.cells[layer][row][col];
                if (!isPipe(pipe.type)) continue;
                Vector3 worldPos = {
                    offsetX + (col + 0.5f) * cellSize,
                    (layer + 0.5f) * cellSize,
                    offsetZ + (row + 0.5f) * cellSize
                };
                int srcNet  = level.getSourceNetworkAt(layer, row, col);
                int termNet = level.getTerminalNetworkAt(layer, row, col);
                Color color = GetPipeDisplayColor(pipe, false, srcNet, termNet);
                DrawPipeModel(pipe, worldPos, cellSize, color, false, srcNet, termNet, level.sourceCount, 1.0f);
            }
        }
    }
}
