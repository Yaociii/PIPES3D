#pragma once
#include "../core/pipe.h"
#include"ui.h"
bool UIDrawSettings(GameConfig& config);
void SaveConfig(const GameConfig& config);
void LoadConfig(GameConfig& config);