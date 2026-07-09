#include "level_manager.h"
#include "level_data.h"
#include <fstream>

LevelData LoadLevelByIndex(int index) {
    switch (index) {
        case 0: return BuildLevel01();
        case 1: return BuildLevel02();
        // BuildLevel03~05 尚未实现，后续补上
        case 2:
        case 3:
        case 4:
        default:
            return LevelData{};
    }
}

void AttachLevelToRuntime(const LevelData& data, GameRuntime& runtime) {
    // 保存所有管道的初始旋转序列（供 ResetLevel 使用）
    runtime.initialHistory.clear();
    runtime.initialHistory.resize(data.depth);
    for (int l = 0; l < data.depth; l++) {
        runtime.initialHistory[l].resize(data.height);
        for (int r = 0; r < data.height; r++) {
            runtime.initialHistory[l][r].resize(data.width);
            for (int c = 0; c < data.width; c++) {
                const Pipe& p = data.cells[l][r][c];
                runtime.initialHistory[l][r][c] = p.rotationHistory;
            }
        }
    }

    // 重置游戏运行时状态
    runtime.moveCount = 0;
    runtime.elapsedTime = 0.0f;
    runtime.selectedLayer = -1;
    runtime.selectedRow = -1;
    runtime.selectedCol = -1;
    runtime.activeLayer = 0;
    runtime.boardChanged = false;
    runtime.connectivityUpdated = false;
    runtime.levelLoaded = true;
    runtime.levelCompleted = false;
    runtime.state = GameState::PLAYING;
}

void SaveProgress(int index) {
    std::ofstream file("progress.dat");
    if (file.is_open()) {
        file << index;
    }
}

int LoadProgress() {
    std::ifstream file("progress.dat");
    int index = 0;  // 默认返回 0（仅第1关解锁）
    if (file.is_open()) {
        file >> index;
    }
    return index;
}
