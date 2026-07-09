#include "level_data.h"
using namespace std;

LevelData BuildLevel01() {
    LevelData data;
    data.name = "Level 01";
    data.width = 4; data.height = 4; data.depth = 1;
    data.source = { 0, 1, 1 };
    data.terminals = {
      {0, 0, 0},
      {0, 2, 0},
      {0, 3, 3},
      {0, 0, 3},
      {0, 0, 2},
    };

    data.cells.resize(1);
    data.cells[0].resize(4, std::vector<Pipe>(4));

    // rotationHistory: 0=Y顺时针, 1=Y逆时针, 2=X顺时针, 3=X逆时针
    // 旧{yRotation, xRotation} ，是先绕Y轴进行yRotation次旋转，再绕X轴进行xRotation次旋转，旋转方向均为顺时针
    // 于是，新: {0重复yR次, 2重复xR次}

    // (0,0,0) TERMINAL {0,0}
    data.cells[0][0][0].type = PipeType::TERMINAL;

    // (0,0,1) L_BEND {0,3} → X顺×3
    data.cells[0][0][1].type = PipeType::L_BEND;
    data.cells[0][0][1].rotationHistory = {2, 2, 2};

    // (0,0,2) TERMINAL {0,0}
    data.cells[0][0][2].type = PipeType::TERMINAL;

    // (0,0,3) TERMINAL {0,0}
    data.cells[0][0][3].type = PipeType::TERMINAL;

    // (0,1,0) L_BEND {2,1} → Y顺×2, X顺×1
    data.cells[0][1][0].type = PipeType::L_BEND;
    data.cells[0][1][0].rotationHistory = {0, 0, 2};

    // (0,1,1) CROSS {0,0}
    data.cells[0][1][1].type = PipeType::CROSS;

    // (0,1,2) L_BEND {2,3} → Y顺×2, X顺×3
    data.cells[0][1][2].type = PipeType::L_BEND;
    data.cells[0][1][2].rotationHistory = {0, 0, 2, 2, 2};

    // (0,1,3) STRAIGHT {0,0}
    data.cells[0][1][3].type = PipeType::STRAIGHT;

    // (0,2,0) TERMINAL {0,0}
    data.cells[0][2][0].type = PipeType::TERMINAL;

    // (0,2,1) STRAIGHT {1,0} → Y顺×1
    data.cells[0][2][1].type = PipeType::STRAIGHT;
    data.cells[0][2][1].rotationHistory = {0};

    // (0,2,2) L_BEND {0,3} → X顺×3
    data.cells[0][2][2].type = PipeType::L_BEND;
    data.cells[0][2][2].rotationHistory = {2, 2, 2};

    // (0,2,3) L_BEND {0,1} → X顺×1
    data.cells[0][2][3].type = PipeType::L_BEND;
    data.cells[0][2][3].rotationHistory = {2};

    // (0,3,0) L_BEND {0,3} → X顺×3
    data.cells[0][3][0].type = PipeType::L_BEND;
    data.cells[0][3][0].rotationHistory = {2, 2, 2};

    // (0,3,1) T_JUNC {0,1} → X顺×1
    data.cells[0][3][1].type = PipeType::T_JUNC;
    data.cells[0][3][1].rotationHistory = {2};

    // (0,3,2) STRAIGHT {1,0} → Y顺×1
    data.cells[0][3][2].type = PipeType::STRAIGHT;
    data.cells[0][3][2].rotationHistory = {0};

    // (0,3,3) TERMINAL {0,0}
    data.cells[0][3][3].type = PipeType::TERMINAL;

    return data;
}

LevelData BuildLevel02() {
    LevelData data;
    data.name = "Level 02";
    data.width = 5; data.height = 5; data.depth = 1;
    data.source = { 0, 2, 2 };
    data.terminals = {
      {0, 0, 0},
      {0, 0, 1},
      {0, 1, 3},
      {0, 1, 4},
      {0, 0, 4},
      {0, 4, 0},
    };

    data.cells.resize(1);
    data.cells[0].resize(5, std::vector<Pipe>(5));

    // rotationHistory: 0=Y顺时针, 1=Y逆时针, 2=X顺时针, 3=X逆时针
    // 旧{yRotation, xRotation} → 新: {0重复yR次, 2重复xR次}

    // (0,0,0) TERMINAL {1,2} → Y顺×1, X顺×2
    data.cells[0][0][0].type = PipeType::TERMINAL;
    data.cells[0][0][0].rotationHistory = {0, 2, 2};

    // (0,0,1) TERMINAL {1,2} → Y顺×1, X顺×2
    data.cells[0][0][1].type = PipeType::TERMINAL;
    data.cells[0][0][1].rotationHistory = {0, 2, 2};

    // (0,0,2) L_BEND {0,3} → X顺×3
    data.cells[0][0][2].type = PipeType::L_BEND;
    data.cells[0][0][2].rotationHistory = {2, 2, 2};

    // (0,0,3) STRAIGHT {1,1} → Y顺×1, X顺×1
    data.cells[0][0][3].type = PipeType::STRAIGHT;
    data.cells[0][0][3].rotationHistory = {0, 2};

    // (0,0,4) TERMINAL {2,0} → Y顺×2
    data.cells[0][0][4].type = PipeType::TERMINAL;
    data.cells[0][0][4].rotationHistory = {0, 0};

    // (0,1,0) STRAIGHT {1,1} → Y顺×1, X顺×1
    data.cells[0][1][0].type = PipeType::STRAIGHT;
    data.cells[0][1][0].rotationHistory = {0, 2};

    // (0,1,1) STRAIGHT {1,1} → Y顺×1, X顺×1
    data.cells[0][1][1].type = PipeType::STRAIGHT;
    data.cells[0][1][1].rotationHistory = {0, 2};

    // (0,1,2) STRAIGHT {1,1} → Y顺×1, X顺×1
    data.cells[0][1][2].type = PipeType::STRAIGHT;
    data.cells[0][1][2].rotationHistory = {0, 2};

    // (0,1,3) TERMINAL {1,3} → Y顺×1, X顺×3
    data.cells[0][1][3].type = PipeType::TERMINAL;
    data.cells[0][1][3].rotationHistory = {0, 2, 2, 2};

    // (0,1,4) TERMINAL {1,2} → Y顺×1, X顺×2
    data.cells[0][1][4].type = PipeType::TERMINAL;
    data.cells[0][1][4].rotationHistory = {0, 2, 2};

    // (0,2,0) STRAIGHT {0,0}
    data.cells[0][2][0].type = PipeType::STRAIGHT;

    // (0,2,1) STRAIGHT {0,0}
    data.cells[0][2][1].type = PipeType::STRAIGHT;

    // (0,2,2) STRAIGHT {0,0} — 水源
    data.cells[0][2][2].type = PipeType::STRAIGHT;

    // (0,2,3) STRAIGHT {0,0}
    data.cells[0][2][3].type = PipeType::STRAIGHT;

    // (0,2,4) STRAIGHT {1,0} → Y顺×1
    data.cells[0][2][4].type = PipeType::STRAIGHT;
    data.cells[0][2][4].rotationHistory = {0};

    // (0,3,0) L_BEND {1,2} → Y顺×1, X顺×2
    data.cells[0][3][0].type = PipeType::L_BEND;
    data.cells[0][3][0].rotationHistory = {0, 2, 2};

    // (0,3,1) CROSS {0,0}
    data.cells[0][3][1].type = PipeType::CROSS;

    // (0,3,2) T_JUNC {1,3} → Y顺×1, X顺×3
    data.cells[0][3][2].type = PipeType::T_JUNC;
    data.cells[0][3][2].rotationHistory = {0, 2, 2, 2};

    // (0,3,3) L_BEND {0,0}
    data.cells[0][3][3].type = PipeType::L_BEND;

    // (0,3,4) STRAIGHT {1,0} → Y顺×1
    data.cells[0][3][4].type = PipeType::STRAIGHT;
    data.cells[0][3][4].rotationHistory = {0};

    // (0,4,0) TERMINAL {0,0}
    data.cells[0][4][0].type = PipeType::TERMINAL;

    // (0,4,1) T_JUNC {1,2} → Y顺×1, X顺×2
    data.cells[0][4][1].type = PipeType::T_JUNC;
    data.cells[0][4][1].rotationHistory = {0, 2, 2};

    // (0,4,2) STRAIGHT {1,0} → Y顺×1
    data.cells[0][4][2].type = PipeType::STRAIGHT;
    data.cells[0][4][2].rotationHistory = {0};

    // (0,4,3) STRAIGHT {1,0} → Y顺×1
    data.cells[0][4][3].type = PipeType::STRAIGHT;
    data.cells[0][4][3].rotationHistory = {0};

    // (0,4,4) L_BEND {0,3} → X顺×3
    data.cells[0][4][4].type = PipeType::L_BEND;
    data.cells[0][4][4].rotationHistory = {2, 2, 2};

    return data;
}
LevelData BuildLevel03() {
    LevelData data;
    data.name = "Level 03";
    data.width = 5; data.height = 5; data.depth = 2;
    data.source = { 1, 1, 2 };
    data.terminals = {
      {0, 4, 4},
      {1, 0, 0},
      {1, 1, 0},
      {1, 2, 0},
      {1, 2, 4},
      {1, 3, 4},
      {1, 1, 4},
      {1, 4, 2},
      {0, 3, 0},
      {0, 4, 0},
      {0, 1, 4},
    };

    data.cells.resize(2);
    data.cells[0].resize(5, std::vector<Pipe>(5));
    data.cells[1].resize(5, std::vector<Pipe>(5));

    // rotationHistory: 0=Y顺时针, 1=Y逆时针, 2=X顺时针, 3=X逆时针
    data.cells[0][0][0].type = PipeType::L_BEND;
    data.cells[0][0][0].rotationHistory = { 2 };
    data.cells[0][0][1].type = PipeType::STRAIGHT;
    data.cells[0][0][1].rotationHistory = { 0, 2 };
    data.cells[0][0][2].type = PipeType::T_JUNC;
    data.cells[0][0][2].rotationHistory = { 0, 2 };
    data.cells[0][0][3].type = PipeType::STRAIGHT;
    data.cells[0][0][4].type = PipeType::L_BEND;
    data.cells[0][0][4].rotationHistory = { 0, 2, 0 };
    data.cells[0][1][0].type = PipeType::T_JUNC;
    data.cells[0][1][0].rotationHistory = { 0 };
    data.cells[0][1][1].type = PipeType::L_BEND;
    data.cells[0][1][1].rotationHistory = { 2 };
    data.cells[0][1][2].type = PipeType::T_JUNC;
    data.cells[0][1][2].rotationHistory = { 2 };
    data.cells[0][1][3].type = PipeType::L_BEND;
    data.cells[0][1][3].rotationHistory = { 2, 0 };
    data.cells[0][1][4].type = PipeType::TERMINAL;
    data.cells[0][1][4].rotationHistory = { 1 };
    data.cells[0][2][0].type = PipeType::L_BEND;
    data.cells[0][2][0].rotationHistory = { 3 };
    data.cells[0][2][1].type = PipeType::L_BEND;
    data.cells[0][2][1].rotationHistory = { 3, 1 };
    data.cells[0][2][2].type = PipeType::T_JUNC;
    data.cells[0][2][3].type = PipeType::T_JUNC;
    data.cells[0][2][4].type = PipeType::L_BEND;
    data.cells[0][2][4].rotationHistory = { 1 };
    data.cells[0][3][0].type = PipeType::TERMINAL;
    data.cells[0][3][1].type = PipeType::T_JUNC;
    data.cells[0][3][2].type = PipeType::T_JUNC;
    data.cells[0][3][2].rotationHistory = { 2, 1 };
    data.cells[0][3][3].type = PipeType::L_BEND;
    data.cells[0][3][3].rotationHistory = { 2 };
    data.cells[0][3][4].type = PipeType::L_BEND;
    data.cells[0][3][4].rotationHistory = { 3, 1 };
    data.cells[0][4][0].type = PipeType::TERMINAL;
    data.cells[0][4][0].rotationHistory = { 0 };
    data.cells[0][4][1].type = PipeType::STRAIGHT;
    data.cells[0][4][2].type = PipeType::T_JUNC;
    data.cells[0][4][3].type = PipeType::T_JUNC;
    data.cells[0][4][3].rotationHistory = { 0 };
    data.cells[0][4][4].type = PipeType::TERMINAL;
    data.cells[0][4][4].rotationHistory = { 0, 0 };
    data.cells[1][0][0].type = PipeType::TERMINAL;
    data.cells[1][0][1].type = PipeType::STRAIGHT;
    data.cells[1][0][1].rotationHistory = { 0 };
    data.cells[1][0][2].type = PipeType::T_JUNC;
    data.cells[1][0][3].type = PipeType::STRAIGHT;
    data.cells[1][0][4].type = PipeType::L_BEND;
    data.cells[1][0][4].rotationHistory = { 2, 0 };
    data.cells[1][1][0].type = PipeType::TERMINAL;
        data.cells[1][1][1].type = PipeType::T_JUNC;
    data.cells[1][1][1].rotationHistory = { 2, 2 };
    data.cells[1][1][2].type = PipeType::STRAIGHT;
    data.cells[1][1][3].type = PipeType::L_BEND;
    data.cells[1][1][3].rotationHistory = { 0, 2, 0 };
    data.cells[1][1][4].type = PipeType::TERMINAL;
    data.cells[1][1][4].rotationHistory = { 0, 0 };
    data.cells[1][2][0].type = PipeType::TERMINAL;
    data.cells[1][2][0].rotationHistory = { 1 };
    data.cells[1][2][1].type = PipeType::L_BEND;
    data.cells[1][2][1].rotationHistory = { 0, 2, 0 };
    data.cells[1][2][2].type = PipeType::L_BEND;
    data.cells[1][2][2].rotationHistory = { 3 };
    data.cells[1][2][3].type = PipeType::CROSS;
    data.cells[1][2][3].rotationHistory = { 2 };
    data.cells[1][2][4].type = PipeType::TERMINAL;
    data.cells[1][2][4].rotationHistory = { 0, 3 };
    data.cells[1][3][0].type = PipeType::L_BEND;
    data.cells[1][3][0].rotationHistory = { 2 };
    data.cells[1][3][1].type = PipeType::STRAIGHT;
    data.cells[1][3][1].rotationHistory = { 0 };
    data.cells[1][3][2].type = PipeType::T_JUNC;
    data.cells[1][3][3].type = PipeType::STRAIGHT;
    data.cells[1][3][3].rotationHistory = { 0 };
    data.cells[1][3][4].type = PipeType::TERMINAL;
    data.cells[1][3][4].rotationHistory = { 0, 2 };
    data.cells[1][4][0].type = PipeType::L_BEND;
    data.cells[1][4][0].rotationHistory = { 0, 2 };
    data.cells[1][4][1].type = PipeType::STRAIGHT;
    data.cells[1][4][2].type = PipeType::TERMINAL;
    data.cells[1][4][2].rotationHistory = { 0, 3 };
    data.cells[1][4][3].type = PipeType::L_BEND;
    data.cells[1][4][3].rotationHistory = { 3 };
    data.cells[1][4][4].type = PipeType::L_BEND;
    data.cells[1][4][4].rotationHistory = { 3, 1 };

    return data;
}   