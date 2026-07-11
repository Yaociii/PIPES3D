// render/board_visual.cpp
#include "board_visual.h"

void DrawBoardBase(int width, int height, int depth, float cellSize) {
    // 计算整体偏移使棋盘居中
    float offsetX = -(width - 1) * cellSize * 0.5f;
    float offsetZ = -(height - 1) * cellSize * 0.5f;

    for (int layer = 0; layer <= depth; layer++) {
        float y = layer * cellSize;  // 层间垂直间距

        // 半透明底板
        Vector2 planeSize = { width * cellSize + 0.8f, height * cellSize + 0.8f };
        Vector3 center = { offsetX + (width - 1) * cellSize * 0.5f, y - 0.05f, offsetZ + (height - 1) * cellSize * 0.5f };
        //DrawPlane(center, planeSize, Color { 40, 40, 60, 180 });

        // 绘制该层网格线
        DrawGridLinesAtLayer(layer, width, height, cellSize);
    }
    //层间垂直连接线
    DrawLayerConnectors(width, height, depth, cellSize);

}


void DrawGridLinesAtLayer(int layer, int gridW, int gridH, float cellSize) {
    float offsetX = -(gridW - 1) * cellSize * 0.5f;
    float offsetZ = -(gridH - 1) * cellSize * 0.5f;
    float y = layer * cellSize;

    for (int i = 0; i <= gridW; i++) {
        float x = offsetX + i * cellSize;
        DrawLine3D({ x, y, offsetZ }, { x, y, offsetZ + gridH * cellSize }, { 80, 80, 120, 150 });

    }
    for (int i = 0; i <= gridH; i++) {
        float z = offsetZ + i * cellSize;
        DrawLine3D({ offsetX, y, z }, { offsetX + gridW * cellSize, y, z }, { 80, 80, 120, 150 });
    }
}
void DrawLayerConnectors(int width, int height, int depth, float cellSize)
{
    float offsetX = -(width - 1) * cellSize * 0.5f;
    float offsetZ = -(height - 1) * cellSize * 0.5f;
    Color verticalColor = Color{ 60, 60, 100, 100 };

    for (int layer = 0; layer <= depth - 1; layer++)
    {
        float yBottom = layer * cellSize;
        float yTop = (layer + 1) * cellSize;

        for (int row = 0; row <= height; row++)
        {
            for (int col = 0; col <= width; col++)
            {
                float x = offsetX + col * cellSize;
                float z = offsetZ + row * cellSize;

                // 用细圆柱体画垂直线，看起来更立体
                DrawCylinderEx
                (
                    { x, yBottom, z },
                    { x, yTop, z },
                    0.03f, 0.03f, 4,
                    verticalColor
                );
            }
        }
    }
}