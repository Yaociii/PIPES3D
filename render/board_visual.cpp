#include "board_visual.h"
#include "../core/pipe.h"
#include <cmath>

void DrawCozyBackdrop() {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    // 暖奶油色到柔杏纸张垂直渐变
    DrawRectangleGradientV(0, 0, sw, sh, Color{ 252, 247, 236, 255 }, Color{ 237, 226, 206, 255 });

    // 极轻盈的像素点阵背景纹理（低对比度，不抢 3D 棋盘焦点）
    const int step = 32;
    Color dotCol = { 196, 180, 156, 38 };
    for (int y = 16; y < sh; y += step) {
        for (int x = 16; x < sw; x += step) {
            DrawRectangle(x, y, 2, 2, dotCol);
        }
    }
}

void DrawBoardBase(int width, int height, int depth, float cellSize, int layerFilter) {
    float boardW = width  * cellSize;
    float boardH = height * cellSize;

    // 1. 精致双层像素体素底座托盘（位于 y = 0 之下，瞬间建立桌面立体感）
    float pad = cellSize * 0.28f;
    float topThick = 0.22f;
    float botThick = 0.28f;
    // 上层浅暖石板
    DrawCube({ 0.0f, -topThick * 0.5f - 0.02f, 0.0f }, boardW + pad, topThick, boardH + pad, Color{ 228, 216, 194, 255 });
    DrawCubeWires({ 0.0f, -topThick * 0.5f - 0.02f, 0.0f }, boardW + pad, topThick, boardH + pad, Color{ 168, 152, 128, 180 });
    // 下层深胡桃木/陶土托底
    DrawCube({ 0.0f, -topThick - botThick * 0.5f - 0.02f, 0.0f }, boardW + pad * 1.45f, botThick, boardH + pad * 1.45f, Color{ 176, 156, 130, 255 });
    DrawCubeWires({ 0.0f, -topThick - botThick * 0.5f - 0.02f, 0.0f }, boardW + pad * 1.45f, botThick, boardH + pad * 1.45f, Color{ 124, 108, 88, 170 });

    // 底座表层棋盘格微弱方砖纹
    float offsetX = -boardW * 0.5f;
    float offsetZ = -boardH * 0.5f;
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            Color tile = ((r + c) % 2 == 0) ? Color{ 238, 228, 208, 255 } : Color{ 231, 220, 199, 255 };
            float cx = offsetX + (c + 0.5f) * cellSize;
            float cz = offsetZ + (r + 0.5f) * cellSize;
            DrawCube({ cx, -0.015f, cz }, cellSize * 0.94f, 0.02f, cellSize * 0.94f, tile);
        }
    }

    // 2. 分层轻量化网格线
    for (int layer = 0; layer <= depth; layer++) {
        Color gridCol = { 148, 134, 114, 95 };
        if (layerFilter >= 0) {
            if (layer == layerFilter || layer == layerFilter + 1) {
                gridCol = { 96, 122, 132, 155 }; // 当前聚焦层边框高亮
            } else if (layer > layerFilter + 1) {
                gridCol = { 160, 150, 136, 26 }; // 隐藏上层淡化
            } else {
                gridCol = { 148, 134, 114, 55 };
            }
        }
        DrawGridLinesAtLayer(layer, width, height, cellSize, gridCol);
    }

    // 3. 轻量外框立柱（仅画棋盘外围角柱与稀疏立柱，避免 7x6x3 满屏蜘蛛网）
    DrawLayerConnectors(width, height, depth, cellSize, layerFilter);

    // 4. 紧凑三色迷你坐标轴（彻底修复旧版 Y/Z 箭头全为红色的 Bug）
    DrawAxes(width, height, depth, cellSize * 0.95f, 0.045f);
}

void DrawGridLinesAtLayer(int layer, int gridW, int gridH, float cellSize, Color lineColor) {
    float offsetX = -gridW * cellSize * 0.5f;
    float offsetZ = -gridH * cellSize * 0.5f;
    float y = layer * cellSize;

    for (int i = 0; i <= gridW; i++) {
        float x = offsetX + i * cellSize;
        DrawLine3D({ x, y, offsetZ }, { x, y, offsetZ + gridH * cellSize }, lineColor);
    }
    for (int i = 0; i <= gridH; i++) {
        float z = offsetZ + i * cellSize;
        DrawLine3D({ offsetX, y, z }, { offsetX + gridW * cellSize, y, z }, lineColor);
    }
}

void DrawLayerConnectors(int width, int height, int depth, float cellSize, int layerFilter) {
    float offsetX = -width  * cellSize * 0.5f;
    float offsetZ = -height * cellSize * 0.5f;

    for (int layer = 0; layer < depth; layer++) {
        float yBottom = layer * cellSize;
        float yTop    = (layer + 1) * cellSize;
        Color col = (layerFilter >= 0 && layer > layerFilter)
            ? Color{ 156, 146, 132, 22 }
            : Color{ 148, 134, 114, 72 };

        for (int row = 0; row <= height; row++) {
            for (int colIdx = 0; colIdx <= width; colIdx++) {
                // 大棋盘时仅画外边界立柱以保持视野通透
                bool isBorder = (row == 0 || row == height || colIdx == 0 || colIdx == width);
                if (!isBorder && (width * height > 16)) continue;

                float x = offsetX + colIdx * cellSize;
                float z = offsetZ + row * cellSize;
                DrawLine3D({ x, yBottom, z }, { x, yTop, z }, col);
            }
        }
    }
}

void DrawAxes(int width, int height, int depth, float length, float thickness) {
    (void)depth;
    // 放置在棋盘左后外侧一点，干净不遮挡管道
    float offsetX = -width  * CELL_SIZE * 0.5f - CELL_SIZE * 0.42f;
    float offsetZ = -height * CELL_SIZE * 0.5f - CELL_SIZE * 0.42f;
    Vector3 origin = { offsetX, 0.02f, offsetZ };

    Color xCol = { 224, 82,  72,  255 }; // 珊瑚红 X
    Color yCol = { 54,  176, 118, 255 }; // 薄荷绿 Y
    Color zCol = { 62,  136, 232, 255 }; // 天空蓝 Z

    // X 轴
    DrawCylinderEx(origin, { offsetX + length, origin.y, offsetZ }, thickness, thickness, 6, xCol);
    DrawCylinderEx({ offsetX + length, origin.y, offsetZ }, { offsetX + length + 0.28f, origin.y, offsetZ }, 0.095f, 0.0f, 6, xCol);

    // Y 轴（修复：箭头同为绿色）
    DrawCylinderEx(origin, { offsetX, origin.y + length, offsetZ }, thickness, thickness, 6, yCol);
    DrawCylinderEx({ offsetX, origin.y + length, offsetZ }, { offsetX, origin.y + length + 0.28f, offsetZ }, 0.095f, 0.0f, 6, yCol);

    // Z 轴（修复：箭头同为蓝色）
    DrawCylinderEx(origin, { offsetX, origin.y, offsetZ + length }, thickness, thickness, 6, zCol);
    DrawCylinderEx({ offsetX, origin.y, offsetZ + length }, { offsetX, origin.y, offsetZ + length + 0.28f }, 0.095f, 0.0f, 6, zCol);

    // 体素原点方块
    DrawCube(origin, 0.20f, 0.20f, 0.20f, Color{ 68, 62, 56, 255 });
}
