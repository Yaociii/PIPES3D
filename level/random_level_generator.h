#pragma once
#include "../core/pipe.h"
#include <cstdint>

/**
 * 生成一个随机关卡数据（第12关专用）
 *
 * 内部使用 Kruskal 算法生成随机连通树，
 * 再通过剪枝制造 EMPTY 格子，自动选择水源和终端，
 * 最终返回可直接使用的 LevelData。
 *
 * @param seed  随机种子，相同种子可复现同一关卡
 * @return      生成成功返回完整 LevelData；
 *              失败（极端情况）返回 name 为空的 LevelData
 */
LevelData GenerateRandomLevel(uint32_t seed);
