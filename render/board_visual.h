#pragma once
#include "raylib.h"

// 绘制 2D 暖色像素独立解谜风渐变背景（在 BeginMode3D 之前调用）
void DrawCozyBackdrop();

// 绘制体素棋盘底座、分层网格与修复后的彩色坐标轴
void DrawBoardBase(int width, int height, int depth, float cellSize, int layerFilter = -1);
void DrawGridLinesAtLayer(int layer, int gridW, int gridH, float cellSize, Color lineColor);
void DrawLayerConnectors(int width, int height, int depth, float cellSize, int layerFilter = -1);
void DrawAxes(int width, int height, int depth, float length, float thickness);
