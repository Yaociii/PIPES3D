#pragma once
#include "../core/pipe.h"

LevelData LoadLevelByIndex(int index);
void AttachLevelToRuntime(const LevelData& data, GameRuntime& runtime);
void SaveProgress(int index);
int LoadProgress();
