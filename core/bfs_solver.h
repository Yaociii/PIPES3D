#pragma once
#include "pipe.h"

// 运行多源 BFS 连通性与异色冲突检测；返回是否满足通关条件
bool SolveBFS(LevelData& level, GameRuntime* rt = nullptr);

// 两段式前沿智能提示：
// 返回 true 表示成功找到需要调整的目标管道并填入 outPos/outTargetMask
bool FindFrontierHint(const LevelData& level, GridPos& outPos, uint8_t& outTargetMask);

// 对目标管道执行最短旋转对齐（Stage 2 自动旋转到位）
bool ApplyHintRotation(LevelData& level, const GridPos& pos, uint8_t targetMask);
