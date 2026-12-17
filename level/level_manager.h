#pragma once
#include "../core/pipe.h"
#include <cstdint>

// ===== 第 30 关无尽随机关卡状态标识 =====
extern bool     g_levelIsReplay;     // true=复用上一次的种子，false=新种子
extern uint32_t g_levelSavedSeed;    // 上一次无尽关使用的种子

// 根据索引从 JSON 或随机生成器加载关卡（0..28 固定关卡，29 无尽随机关）
LevelData LoadLevelByIndex(int index);

// 将关卡初始状态附加到运行时，重置计时/步数/提示/教学状态，并立即运行一次 BFS
void AttachLevelToRuntime(LevelData& data, GameRuntime& runtime);

// 进度存取（V2：独立区分已解锁与已通关位掩码，完全兼容旧版单整数 progress.dat）
void SavePlayerProgress(const PlayerProgress& prog);
PlayerProgress LoadPlayerProgress();

// 兼容旧接口
void SaveProgress(int index);
int LoadProgress();
