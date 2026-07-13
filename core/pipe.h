#pragma once
#include<vector>
#include<string>
#include<utility>

//六向定义
enum class Direction {
	RIGHT,  //+x
	LEFT,  //-x
	UP,   //+y
	DOWN,  //-y
	FRONT,  //+z
	BACK   //-z
};

//管道类型
enum class PipeType {
    EMPTY,
    STRAIGHT,
	L_BEND,
	T_JUNC,
	CROSS,
	TERMINAL
};

//游戏状态
enum class GameState {
	MAIN_MENU,
	LEVEL_SELECT,
	PLAYING,
	PAUSED,
	LEVEL_COMPLETE,
    RULE,
    SETTINGS
};

//内联辅助函数 取反方向
inline Direction oppositeDir(Direction d) {
	return static_cast<Direction>(
		(static_cast<int>(d) % 2) == 0 ? static_cast<int>(d) + 1 : static_cast<int>(d) - 1
		);
}

//内联辅助函数 判断是否为管道
inline bool isPipe(PipeType t) {
    return t != PipeType::EMPTY;
}

//管道数据结构
//单个管道
struct Pipe {
	PipeType type;
    
     //旋转操作序列， 0=Y轴逆时针，1=Y轴顺时针，2=X轴顺时针，3=X轴逆时针
    std::vector<int> rotationHistory;

    //连通性
    bool isConnected = false;

    //接口方向
	void getInterfaces(bool out[6]) const;
};


// ---------- 棋盘数据结构 ----------

// 水源/终端位置
struct GridPos {
    int layer = 0;
    int row = 0;
    int col = 0;
};

//渲染配置常量
const float CELL_SIZE = 2.0f;   // 每个格子的边长（世界单位）

// 关卡数据
struct LevelData {
    std::string name;                    // 关卡名称
    int width = 3;                      // 列数（X轴）
    int height = 3;                      // 行数（Z轴）
    int depth = 1;                      // 层数（Y轴，1=纯2D）
    GridPos source;                      // 水源起始位置
    std::vector<GridPos> terminals;      // 所有终端管位置

    // 棋盘数据：cells[layer][row][col]
    std::vector<std::vector<std::vector<Pipe>>> cells;
};

// ---------- 全局游戏状态 ----------

//游戏配置
struct GameConfig {
    float musicVolume = 0.8f;  //背景音量
    float sfxVolume = 1.0f;  //游戏音效
    bool  fullscreen = false;  //全屏与否
};


// 游戏运行时状态（单例，在main.cpp中定义）
struct GameRuntime {
    GameState state = GameState::MAIN_MENU;

    //游戏内状态
    int currentLevel = 0;          // 当前关卡索引
    int moveCount = 0;          // 操作步数
    float elapsedTime = 0.0f;       // 当前关卡用时（秒）
    float completeDelayTimer = 0.0f;   // 通关延迟计时（秒），>0 表示已通关等待弹窗中


    // 当前选中管道（-1表示未选中）
    int selectedLayer = -1;
    int selectedRow = -1;
    int selectedCol = -1;

    // 当前编辑层（选中管道时自动更新为该管道所在层）
    int activeLayer = 0;

    // 重置用：保存所有管道初始的旋转操作序列
    // initialRot[layer][row][col] = initialHistory
    std::vector<std::vector<std::vector<std::vector<int>>>> initialHistory;

    // 标记位（模块间通信）
    bool boardChanged = false;  // 管道被旋转，需重新BFS
    bool connectivityUpdated = false;  // BFS完成，渲染需刷新颜色
    bool levelLoaded = false;  // 新关卡加载，渲染需重建
    bool levelCompleted = false;//关卡通关，渲染通关效果

    //游戏配置（为音乐音效预留）
    GameConfig config;
};