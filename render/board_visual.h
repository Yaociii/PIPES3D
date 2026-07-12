#pragma once
#include "raylib.h"

void DrawBoardBase(int width, int height, int depth, float cellSize);
void DrawGridLinesAtLayer(int layer, int gridW, int gridH, float cellSize);//平面网格线
void DrawLayerConnectors(int width, int height, int depth, float cellSize);//层间连接线
void DrawAxes(int width, int height, int depth, float length, float thickness);//新增，画坐标轴