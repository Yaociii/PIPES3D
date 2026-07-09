#include "renderer.h"
#include "board_visual.h"
#include "pipe_model.h"
#include "water_effect.h"
#include <cstdio>

static RenderConfig g_config;

void SetRenderConfig(const RenderConfig& config) {
    g_config = config;
    printf("[Renderer] 配置已更新: cellSize=%.2f\n", config.cellSize);
}

void RenderBoard(const LevelData& level, const GameRuntime& rt) {
    // 提取棋盘尺寸
    int width = level.width;
    int height = level.height;
    int depth = level.depth;
    float cellSize = g_config.cellSize;

    // 1. 绘制底板 + 网格线（所有层）
    DrawBoardBase(width, height, depth, cellSize);

    // 2. 遍历所有管道
    for (int layer = 0; layer < depth; layer++) {
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                const Pipe& pipe = level.cells[layer][row][col];

                // 计算世界坐标
                float offsetX = -(width - 1) * cellSize * 0.5f;
                float offsetZ = -(height - 1) * cellSize * 0.5f;
                float y = layer * (cellSize + 0.3f);
                Vector3 worldPos = {
                    offsetX + col * cellSize + cellSize * 0.5f,//+0.5cellSize
                    y + cellSize * 0.5,
                    offsetZ + row * cellSize + cellSize * 0.5f
                };
                //判断是否是水源
                bool isSource = (layer==level.source.layer &&
                    row==level.source.row &&
                    col==level.source.col);
                // 判断是否被选中
                bool selected = (rt.selectedLayer == layer &&
                    rt.selectedRow == row &&
                    rt.selectedCol == col);

                // 获取颜色
                Color color = GetPipeDisplayColor(pipe, selected, isSource);

                // 绘制管道模型
                DrawPipeModel(pipe.type, pipe.rotationHistory,
                    worldPos, cellSize, color, selected,isSource);
            }
        }
    }
}