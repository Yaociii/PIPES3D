#pragma once
#include "../core/pipe.h"
#include <cstdint>
#include <string>

/**
 * 生成自定义规格的关卡（支持 1 / 2 / 3 个互不相交水源网络，并自动记录标准解掩码）
 */
LevelData GenerateCustomLevel(
    int width,
    int height,
    int depth,
    float emptyRatio,
    int numSources,
    uint32_t seed,
    const std::string& name = "Random Level"
);

/**
 * 生成无尽随机关卡（第 30 关专用，随机包含 1~3 个互不相交的水源网络）
 */
LevelData GenerateRandomLevel(uint32_t seed);
