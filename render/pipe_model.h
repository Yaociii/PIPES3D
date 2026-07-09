
// pipe_model.h
#pragma once
#include "raylib.h"
#include "../core/pipe.h"  
#include <vector>

// ✅ 参数改为 rotationHistory
void DrawPipeModel(PipeType type, const std::vector<int>& rotationHistory,
    Vector3 worldPos, float cellSize, Color color, bool selected,bool isSource);