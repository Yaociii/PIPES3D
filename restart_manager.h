#pragma once
#include"pipe.h"
void SaveInitialState(const LevelData& level, GameRuntime& rt);
void ResetLevel(GameRuntime& rt, LevelData& level);