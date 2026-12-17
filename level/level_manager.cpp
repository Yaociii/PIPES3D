#include "level_manager.h"
#include "random_level_generator.h"
#include "../core/bfs_solver.h"
#include "../json.hpp"
#include <cstdio>
#include <fstream>
#include <random>
#include <string>

using json = nlohmann::json;

bool     g_levelIsReplay  = false;
uint32_t g_levelSavedSeed = 0;

static PipeType StringToPipeType(const std::string& s) {
    if (s == "STRAIGHT") return PipeType::STRAIGHT;
    if (s == "L_BEND")   return PipeType::L_BEND;
    if (s == "T_JUNC")   return PipeType::T_JUNC;
    if (s == "CROSS")    return PipeType::CROSS;
    if (s == "TERMINAL") return PipeType::TERMINAL;
    return PipeType::EMPTY;
}

static LevelData ParseLevelFromStream(std::istream& stream) {
    json j = json::parse(stream);

    LevelData data;
    data.name   = j.value("name", "Level");
    data.width  = j["width"].get<int>();
    data.height = j["height"].get<int>();
    data.depth  = j["depth"].get<int>();

    // 多源支持（兼容旧版单源 "source" 字段）
    if (j.contains("sources") && j["sources"].is_array() && !j["sources"].empty()) {
        int idx = 0;
        for (const auto& s : j["sources"]) {
            SourceNode sn;
            sn.pos.layer = s["layer"].get<int>();
            sn.pos.row   = s["row"].get<int>();
            sn.pos.col   = s["col"].get<int>();
            sn.network   = s.value("network", idx);
            data.sources.push_back(sn);
            ++idx;
        }
        data.source = data.sources[0].pos;
    } else if (j.contains("source")) {
        data.source.layer = j["source"]["layer"].get<int>();
        data.source.row   = j["source"]["row"].get<int>();
        data.source.col   = j["source"]["col"].get<int>();
        data.sources.push_back({ data.source, 0 });
    }
    data.sourceCount = static_cast<int>(data.sources.size());

    for (const auto& t : j["terminals"]) {
        GridPos pos;
        pos.layer = t["layer"].get<int>();
        pos.row   = t["row"].get<int>();
        pos.col   = t["col"].get<int>();
        data.terminals.push_back(pos);
        data.terminalNetworks.push_back(t.value("network", 0));
    }

    data.cells.resize(data.depth);
    for (int l = 0; l < data.depth; l++) {
        data.cells[l].resize(data.height);
        for (int r = 0; r < data.height; r++) {
            data.cells[l][r].resize(data.width);
            for (int c = 0; c < data.width; c++) {
                const auto& cell = j["cells"][l][r][c];
                Pipe& p = data.cells[l][r][c];
                p.type = StringToPipeType(cell["type"].get<std::string>());
                for (const auto& rot : cell["rotations"]) {
                    p.rotationHistory.push_back(rot.get<int>());
                }
                if (cell.contains("solution")) {
                    p.solutionMask = static_cast<uint8_t>(cell["solution"].get<int>());
                }
                if (cell.contains("network")) {
                    p.solutionNetwork = cell["network"].get<int>();
                }
            }
        }
    }

    return data;
}

LevelData LoadLevelByIndex(int index) {
    // —— 第 30 关（index == ENDLESS_LEVEL_INDEX）：无尽随机工坊 ——
    if (index == ENDLESS_LEVEL_INDEX) {
        uint32_t seed;
        if (g_levelIsReplay && g_levelSavedSeed != 0) {
            seed = g_levelSavedSeed;
            g_levelIsReplay = false;
        } else {
            std::random_device rd;
            seed = rd();
            if (seed == 0) seed = 20261213u;
            g_levelSavedSeed = seed;
        }
        return GenerateRandomLevel(seed);
    }

    char filename[64];
    std::snprintf(filename, sizeof(filename), "level/level_%02d.json", index + 1);

    std::ifstream file(filename);
    if (!file.is_open()) {
        return LevelData{};
    }

    return ParseLevelFromStream(file);
}

void AttachLevelToRuntime(LevelData& data, GameRuntime& runtime) {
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
    runtime.hintCount = 0;
    runtime.elapsedTime = 0.0f;
    runtime.hasConflict = false;
    runtime.connectedTerminals = 0;
    runtime.totalTerminals = static_cast<int>(data.terminals.size());

    runtime.selectedLayer = -1;
    runtime.selectedRow = -1;
    runtime.selectedCol = -1;
    runtime.activeLayer = 0;
    runtime.layerFilter = -1;
    runtime.precisionSelectMode = false;

    runtime.hintActive = false;
    runtime.hintPos = { -1, -1, -1 };
    runtime.hintTargetMask = 0;
    runtime.hintToastTimer = 0.0f;
    runtime.hintNoneFound = false;

    // 重置教学追踪
    runtime.tutSelectedPipe = false;
    runtime.tutRotatedPipe = false;
    runtime.tutOrbitedCam = false;
    runtime.tutZoomedCam = false;
    runtime.tutPannedCam = false;
    runtime.tutUsedLayerSlice = false;
    runtime.tutRestoredAllLayers = false;
    runtime.tutUsedClickThrough = false;
    runtime.tutUsedPrecisionMode = false;
    runtime.tutMovedPrecisionCursor = false;
    runtime.tutUsedHint = false;

    runtime.boardChanged = false;
    runtime.connectivityUpdated = true;
    runtime.levelLoaded = true;
    runtime.levelCompleted = false;
    runtime.completeDelayTimer = 0.0f;

    // 进关第 0 帧即计算一次连通状态，让水源和已有连接立刻发光
    SolveBFS(data, &runtime);
}

void SavePlayerProgress(const PlayerProgress& prog) {
    std::ofstream file("progress.dat");
    if (file.is_open()) {
        file << "V2 " << prog.unlockedMask << " " << prog.clearedMask << "\n";
    }
}

PlayerProgress LoadPlayerProgress() {
    PlayerProgress prog;
    std::ifstream file("progress.dat");
    if (!file.is_open()) {
        return prog;
    }

    std::string token;
    if (!(file >> token)) {
        return prog;
    }

    if (token == "V2") {
        uint32_t u = 1u, c = 0u;
        if (file >> u >> c) {
            prog.unlockedMask = u | 1u | (1u << ENDLESS_LEVEL_INDEX);
            prog.clearedMask  = c;
        }
    } else {
        // 兼容旧版单一整数格式（0..maxUnlocked 视为已解锁，0..maxUnlocked-1 视为已通关）
        try {
            int maxUnlocked = std::stoi(token);
            if (maxUnlocked < 0) maxUnlocked = 0;
            if (maxUnlocked >= GAME_TOTAL_LEVELS) maxUnlocked = GAME_TOTAL_LEVELS - 1;
            for (int i = 0; i <= maxUnlocked && i < GAME_TOTAL_LEVELS; ++i) {
                prog.unlockedMask |= (1u << i);
            }
            for (int i = 0; i < maxUnlocked && i < ENDLESS_LEVEL_INDEX; ++i) {
                prog.clearedMask |= (1u << i);
            }
        } catch (...) {
            // 保持默认进度
        }
    }
    return prog;
}

void SaveProgress(int index) {
    PlayerProgress prog = LoadPlayerProgress();
    for (int i = 0; i <= index && i < GAME_TOTAL_LEVELS; ++i) {
        prog.unlockedMask |= (1u << i);
    }
    SavePlayerProgress(prog);
}

int LoadProgress() {
    PlayerProgress prog = LoadPlayerProgress();
    int highest = 0;
    for (int i = 0; i < ENDLESS_LEVEL_INDEX; ++i) {
        if (prog.isUnlocked(i)) highest = i;
    }
    return highest;
}
