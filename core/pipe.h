#pragma once
#include <vector>
#include <string>
#include <utility>
#include <cstdint>

// 六向定义
enum class Direction {
    RIGHT,  // +x (bit 0)
    LEFT,   // -x (bit 1)
    UP,     // +y (bit 2)
    DOWN,   // -y (bit 3)
    FRONT,  // +z (bit 4)
    BACK    // -z (bit 5)
};

// 管道类型
enum class PipeType {
    EMPTY,
    STRAIGHT,
    L_BEND,
    T_JUNC,
    CROSS,
    TERMINAL
};

// 游戏状态
enum class GameState {
    MAIN_MENU,
    LEVEL_SELECT,
    PLAYING,
    PAUSED,
    LEVEL_COMPLETE,
    RULE,
    SETTINGS
};

// 内联辅助函数 取反方向
inline Direction oppositeDir(Direction d) {
    return static_cast<Direction>(
        (static_cast<int>(d) % 2) == 0 ? static_cast<int>(d) + 1 : static_cast<int>(d) - 1
    );
}

// 内联辅助函数 判断是否为管道
inline bool isPipe(PipeType t) {
    return t != PipeType::EMPTY;
}

// ---------- 管道数据结构 ----------
struct Pipe {
    PipeType type = PipeType::EMPTY;

    // 旋转操作序列：0=Y轴逆时针(+90), 1=Y轴顺时针(-90), 2=X轴顺时针(-90), 3=X轴逆时针(+90)
    std::vector<int> rotationHistory;

    // 标准解接口掩码（6位bitmask，用于卡关前沿提示）
    uint8_t solutionMask = 0;
    int solutionNetwork = -1;

    // 连通性状态（由 BFS 求解器更新）
    bool isConnected = false;
    int connectedNetwork = -1;   // -1 未连通, 0=蓝源, 1=橙源, 2=紫源
    bool hasConflict = false;    // 异色水源相交冲突标记

    // 平滑旋转视觉动画状态（纯渲染插值，不影响逻辑判定）
    // 残差四元数 (x, y, z, w)，旋转时叠加逆向 90°，逐帧 slerp 回单位四元数 (0,0,0,1)
    float animQuat[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float animProgress = 1.0f;   // 1.0 = 静止完成

    // 接口方向
    void getInterfaces(bool out[6]) const;
    uint8_t getInterfaceMask() const;
    void pushRotationAnimated(int op);
};

// 计算从当前朝向旋转到目标 6-bit 接口掩码的最短操作序列（0~3）
std::vector<int> FindShortestRotationOps(PipeType type, const std::vector<int>& currentHistory, uint8_t targetMask);

// ---------- 棋盘数据结构 ----------

// 水源/终端位置
struct GridPos {
    int layer = 0;
    int row = 0;
    int col = 0;

    bool operator==(const GridPos& o) const {
        return layer == o.layer && row == o.row && col == o.col;
    }
    bool operator!=(const GridPos& o) const { return !(*this == o); }
};

struct SourceNode {
    GridPos pos;
    int network = 0;
};

// 渲染配置常量
const float CELL_SIZE = 2.0f;   // 每个格子的边长（世界单位）

// 关卡总数量：1–29 关固定关卡 + 第 30 关无尽随机关卡
const int GAME_TOTAL_LEVELS = 30;
const int ENDLESS_LEVEL_INDEX = GAME_TOTAL_LEVELS - 1; // index 29

// 玩家进度存档（独立区分“已解锁”与“已通关”，支持任意撬锁跳关而不产生假通关勾）
struct PlayerProgress {
    uint32_t unlockedMask = 1u | (1u << ENDLESS_LEVEL_INDEX); // 第 1 关与第 30 关无尽工坊默认开放
    uint32_t clearedMask  = 0u;

    bool isUnlocked(int idx) const {
        if (idx < 0 || idx >= GAME_TOTAL_LEVELS) return false;
        if (idx == 0 || idx == ENDLESS_LEVEL_INDEX) return true;
        return ((unlockedMask >> idx) & 1u) != 0;
    }

    bool isCleared(int idx) const {
        if (idx < 0 || idx >= ENDLESS_LEVEL_INDEX) return false;
        return ((clearedMask >> idx) & 1u) != 0;
    }

    void unlock(int idx) {
        if (idx >= 0 && idx < GAME_TOTAL_LEVELS) {
            unlockedMask |= (1u << idx);
        }
    }

    void markCleared(int idx) {
        if (idx >= 0 && idx < ENDLESS_LEVEL_INDEX) {
            unlockedMask |= (1u << idx);
            clearedMask  |= (1u << idx);
            if (idx + 1 < ENDLESS_LEVEL_INDEX) {
                unlockedMask |= (1u << (idx + 1));
            }
        }
    }

    int clearedCount() const {
        int cnt = 0;
        for (int i = 0; i < ENDLESS_LEVEL_INDEX; ++i) {
            if (isCleared(i)) ++cnt;
        }
        return cnt;
    }
};

// 关卡数据
struct LevelData {
    std::string name;                        // 关卡名称
    int width = 3;                           // 列数（X轴）
    int height = 3;                          // 行数（Z轴）
    int depth = 1;                           // 层数（Y轴，1=单层）
    int sourceCount = 1;                     // 水源数量（1/2/3）

    GridPos source;                          // 主水源（兼容旧字段，与 sources[0].pos 同步）
    std::vector<SourceNode> sources;         // 全部水源列表（支持单源/双源/三源）
    std::vector<GridPos> terminals;          // 所有终端位置
    std::vector<int> terminalNetworks;       // 每个终端对应的水源网络编号（与 terminals 等长）

    // 棋盘数据：cells[layer][row][col]
    std::vector<std::vector<std::vector<Pipe>>> cells;

    int getSourceNetworkAt(int layer, int row, int col) const {
        for (const auto& s : sources) {
            if (s.pos.layer == layer && s.pos.row == row && s.pos.col == col) {
                return s.network;
            }
        }
        return -1;
    }

    int getTerminalNetworkAt(int layer, int row, int col) const {
        for (size_t i = 0; i < terminals.size(); ++i) {
            if (terminals[i].layer == layer && terminals[i].row == row && terminals[i].col == col) {
                return (i < terminalNetworks.size()) ? terminalNetworks[i] : 0;
            }
        }
        return -1;
    }
};

// ---------- 全局游戏状态 ----------

// 游戏配置
struct GameConfig {
    float musicVolume = 0.8f;  // 背景音量
    float sfxVolume = 1.0f;    // 游戏音效
    bool  fullscreen = false;  // 全屏与否
    int   language = 0;        // 0=简体中文, 1=English, 2=日本語
};

// 游戏运行时状态
struct GameRuntime {
    GameState state = GameState::MAIN_MENU;
    GameState ruleReturnState = GameState::MAIN_MENU;

    // 游戏内状态
    int currentLevel = 0;          // 当前关卡索引 (0..29)
    int moveCount = 0;             // 操作步数
    int hintCount = 0;             // 使用自动提示次数
    float elapsedTime = 0.0f;      // 当前关卡用时（秒）
    float completeDelayTimer = 0.0f;

    // 连通统计与多源冲突
    bool hasConflict = false;
    int connectedTerminals = 0;
    int totalTerminals = 0;

    // 当前选中管道（-1表示未选中）
    int selectedLayer = -1;
    int selectedRow = -1;
    int selectedCol = -1;
    int activeLayer = 0;

    // 层级透视过滤：-1=全部层，0..depth-1=仅突出该层及以下（隐藏更上层并允许鼠标穿透）
    int layerFilter = -1;

    // CapsLock 精选模式标志（false=默认旋转模式，true=精选移动光标模式）
    bool precisionSelectMode = false;

    // 两段式卡关提示状态
    bool hintActive = false;
    GridPos hintPos = { -1, -1, -1 };
    uint8_t hintTargetMask = 0;
    float hintToastTimer = 0.0f;
    bool hintNoneFound = false;

    // 教学引导实时交互跟踪（每关重置）
    bool tutSelectedPipe = false;
    bool tutRotatedPipe = false;
    bool tutOrbitedCam = false;
    bool tutZoomedCam = false;
    bool tutPannedCam = false;
    bool tutUsedLayerSlice = false;
    bool tutRestoredAllLayers = false;
    bool tutUsedClickThrough = false;
    bool tutUsedPrecisionMode = false;
    bool tutMovedPrecisionCursor = false;
    bool tutUsedHint = false;

    // 重置用：保存所有管道初始的旋转操作序列
    std::vector<std::vector<std::vector<std::vector<int>>>> initialHistory;

    // 标记位
    bool boardChanged = false;
    bool connectivityUpdated = false;
    bool levelLoaded = false;
    bool levelCompleted = false;

    // 游戏配置
    GameConfig config;
};
