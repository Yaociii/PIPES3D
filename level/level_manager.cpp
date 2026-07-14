#include "level_manager.h"
#include "random_level_generator.h"
#include "../json.hpp"
#include <cstdio>
#include <fstream>
#include <random>
#include <string>

using json = nlohmann::json;

// ===== 第12关随机关卡全局状态（由 UI 层控制） =====
inline bool     g_levelIsReplay   = false;
uint32_t g_levelSavedSeed  = 0;

// 辅助：字符串 → PipeType
static PipeType StringToPipeType(const std::string& s) {
    if (s == "STRAIGHT") return PipeType::STRAIGHT;
    if (s == "L_BEND")   return PipeType::L_BEND;
    if (s == "T_JUNC")   return PipeType::T_JUNC;
    if (s == "CROSS")    return PipeType::CROSS;
    if (s == "TERMINAL") return PipeType::TERMINAL;
    return PipeType::EMPTY;
}

// 辅助：从已打开的 JSON 流解析 LevelData，LoadLevelByIndex会用
static LevelData ParseLevelFromStream(std::istream& stream) {
    json j = json::parse(stream);

    LevelData data;
    data.name   = j["name"].get<std::string>();
    data.width  = j["width"].get<int>();
    data.height = j["height"].get<int>();
    data.depth  = j["depth"].get<int>();

    data.source.layer = j["source"]["layer"].get<int>();
    data.source.row   = j["source"]["row"].get<int>();
    data.source.col   = j["source"]["col"].get<int>();

    for (auto& t : j["terminals"]) {
        GridPos pos;
        pos.layer = t["layer"].get<int>();
        pos.row   = t["row"].get<int>();
        pos.col   = t["col"].get<int>();
        data.terminals.push_back(pos);
    }

    data.cells.resize(data.depth);
    for (int l = 0; l < data.depth; l++) {
        data.cells[l].resize(data.height);
        for (int r = 0; r < data.height; r++) {
            data.cells[l][r].resize(data.width);
            for (int c = 0; c < data.width; c++) {
                auto& cell = j["cells"][l][r][c];
                data.cells[l][r][c].type = StringToPipeType(
                    cell["type"].get<std::string>()
                );
                for (auto& rot : cell["rotations"]) {
                    data.cells[l][r][c].rotationHistory.push_back(rot.get<int>());
                }
            }
        }
    }

    return data;
}

LevelData LoadLevelByIndex(int index) {
    // —— 第12关（index == 11）：随机关卡 ——
    if (index == 11) {
        uint32_t seed;
        if (g_levelIsReplay) {
            // 重开/replay：复用上一次的种子，关卡不变
            seed = g_levelSavedSeed;
            g_levelIsReplay = false;  // 复位，下次默认新种子
        } else {
            // 从选关菜单进入：生成全新种子
            std::random_device rd;
            seed = rd();
            g_levelSavedSeed = seed;  // 保存，供后续重开使用
        }
        return GenerateRandomLevel(seed);
    }

    char filename[64];
    std::snprintf(filename, sizeof(filename), "level/level_%02d.json", index + 1);

    std::ifstream file(filename);
    if (!file.is_open()) {
        return LevelData{};   // 文件不存在
    }

    return ParseLevelFromStream(file);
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
    runtime.completeDelayTimer = 0.0f;   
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
