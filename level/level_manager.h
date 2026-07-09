#pragma once
#include "../core/pipe.h"

LevelData LoadLevelByIndex(int index);
void AttachLevelToRunTime(const LevelData& data, GameRuntime& runtime);
void SaveProgress(int index);
int LoadProgress();
