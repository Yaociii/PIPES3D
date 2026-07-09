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

    // Pipe{type, yRotation, xRotation} — P1旋转模型(先Y后X, 每次90°)
    data.cells[0][0][0] = { PipeType::TERMINAL, 0, 0 };
    data.cells[0][0][1] = { PipeType::L_BEND, 0, 3 };
    data.cells[0][0][2] = { PipeType::TERMINAL, 0, 0 };
    data.cells[0][0][3] = { PipeType::TERMINAL, 0, 0 };
    data.cells[0][1][0] = { PipeType::L_BEND, 2, 1 };
    data.cells[0][1][1] = { PipeType::CROSS, 0, 0 };
    data.cells[0][1][2] = { PipeType::L_BEND, 2, 3 };
    data.cells[0][1][3] = { PipeType::STRAIGHT, 0, 0 };
    data.cells[0][2][0] = { PipeType::TERMINAL, 0, 0 };
    data.cells[0][2][1] = { PipeType::STRAIGHT, 1, 0 };
    data.cells[0][2][2] = { PipeType::L_BEND, 0, 3 };
    data.cells[0][2][3] = { PipeType::L_BEND, 0, 1 };
    data.cells[0][3][0] = { PipeType::L_BEND, 0, 3 };
    data.cells[0][3][1] = { PipeType::T_JUNC, 0, 1 };
    data.cells[0][3][2] = { PipeType::STRAIGHT, 1, 0 };
    data.cells[0][3][3] = { PipeType::TERMINAL, 0, 0 };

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

    // Pipe{type, yRotation, xRotation} — P1旋转模型(先Y后X, 一次90°)
    data.cells[0][0][0] = { PipeType::TERMINAL, 1, 2 };
    data.cells[0][0][1] = { PipeType::TERMINAL, 1, 2 };
    data.cells[0][0][2] = { PipeType::L_BEND, 0, 3 };
    data.cells[0][0][3] = { PipeType::STRAIGHT, 1, 1 };
    data.cells[0][0][4] = { PipeType::TERMINAL, 2, 0 };
    data.cells[0][1][0] = { PipeType::STRAIGHT, 1, 1 };
    data.cells[0][1][1] = { PipeType::STRAIGHT, 1, 1 };
    data.cells[0][1][2] = { PipeType::STRAIGHT, 1, 1 };
    data.cells[0][1][3] = { PipeType::TERMINAL, 1, 3 };
    data.cells[0][1][4] = { PipeType::TERMINAL, 1, 2 };
    data.cells[0][2][0] = { PipeType::STRAIGHT, 0, 0 };
    data.cells[0][2][1] = { PipeType::STRAIGHT, 0, 0 };
    data.cells[0][2][2] = { PipeType::STRAIGHT, 0, 0 };
    data.cells[0][2][3] = { PipeType::STRAIGHT, 0, 0 };
    data.cells[0][2][4] = { PipeType::STRAIGHT, 1, 0 };
    data.cells[0][3][0] = { PipeType::L_BEND, 1, 2 };
    data.cells[0][3][1] = { PipeType::CROSS, 0, 0 };
    data.cells[0][3][2] = { PipeType::T_JUNC, 1, 3 };
    data.cells[0][3][3] = { PipeType::L_BEND, 0, 0 };
    data.cells[0][3][4] = { PipeType::STRAIGHT, 1, 0 };
    data.cells[0][4][0] = { PipeType::TERMINAL, 0, 0 };
    data.cells[0][4][1] = { PipeType::T_JUNC, 1, 2 };
    data.cells[0][4][2] = { PipeType::STRAIGHT, 1, 0 };
    data.cells[0][4][3] = { PipeType::STRAIGHT, 1, 0 };
    data.cells[0][4][4] = { PipeType::L_BEND, 0, 3 };

    return data;
}