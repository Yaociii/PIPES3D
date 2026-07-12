// render/board_visual.cpp
#include "board_visual.h"

void DrawBoardBase(int width, int height, int depth, float cellSize) {
    // 计算整体偏移使棋盘居中
    float offsetX = -width  * cellSize * 0.5f;//1
    float offsetZ = -height  * cellSize * 0.5f;//1

    for (int layer = 0; layer <= depth; layer++) {
        float y = layer * cellSize;  // 层间垂直间距

        // 绘制该层网格线
        DrawGridLinesAtLayer(layer, width, height, cellSize);
    }
    //层间垂直连接线
    DrawLayerConnectors(width, height, depth, cellSize);
    //新增，画坐标轴
    DrawAxes(width, height, depth, cellSize*1.5, 0.05f);  // 长度3，粗细0.05
}


void DrawGridLinesAtLayer(int layer, int gridW, int gridH, float cellSize) {
    float offsetX = -gridW  * cellSize * 0.5f;//1
    float offsetZ = -gridH  * cellSize * 0.5f;//1
    float y = layer * cellSize;

    for (int i = 0; i <= gridW; i++) {
        float x = offsetX + i * cellSize;
        DrawLine3D({ x, y, offsetZ }, { x, y, offsetZ + gridH * cellSize }, { 70, 65, 60, 100 });

    }
    for (int i = 0; i <= gridH; i++) {
        float z = offsetZ + i * cellSize;
        DrawLine3D({ offsetX, y, z }, { offsetX + gridW * cellSize, y, z }, { 70, 65, 60, 100 });
    }
}
void DrawLayerConnectors(int width, int height, int depth, float cellSize)
{
    float offsetX = -width  * cellSize * 0.5f;//1
    float offsetZ = -height * cellSize * 0.5f;//1
    Color verticalColor = Color{ 70, 65, 60, 100 };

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
                    0.01f, 0.01f, 4,
                    verticalColor
                );
            }
        }
    }
}
// 新增，绘制坐标轴（X红色，Y绿色，Z蓝色）
void DrawAxes(int width, int height, int depth,float length, float thickness) {

    float offsetX = -width * length* 0.5f;//1
    float offsetZ = -height * length * 0.5f;//1

    Vector3 origin = { offsetX, 0 ,offsetZ };

    // X轴 → 红色
    DrawCylinderEx(
        origin,
        { length+ offsetX, 0, offsetZ },
        thickness, thickness, 4,
        RED
    );
    // X轴箭头（小锥体）
    DrawCylinderEx(
        { length+offsetX, 0,  offsetZ },
        { length+0.4f+ offsetX , 0, offsetZ },
        0.1f,                       
        0.0f,                       
        10,                          
        RED
    );
   
    // Y轴 → 绿色
    DrawCylinderEx(
        origin,
        { 0+ offsetX, length, offsetZ },
        thickness, thickness, 4,
        GREEN
    );
    DrawCylinderEx(
        { 0+ offsetX,length, offsetZ },
        { 0+ offsetX,length+0.4f , offsetZ },
        0.1f,
        0.0f,
        10,
        RED
    );;

    // Z轴 → 蓝色
    DrawCylinderEx(
        origin,
        { 0+ offsetX, 0, length+ offsetZ },
        thickness, thickness, 4,
        BLUE
    );
    DrawCylinderEx(
        { 0+ offsetX,0,length+ offsetZ },
        { 0+ offsetX,0,length+0.4f+ offsetZ },
        0.1f,
        0.0f,
        10,
        RED
    );;

    // 原点小球
    DrawSphere(origin, 0.15f, BLACK);
}
