#include"restart_manager.h"
void SaveInitialState(const LevelData& level, GameRuntime& rt) {
	rt.initialHistory.clear();
	rt.initialHistory.resize(level.depth);
	for (int layer = 0; layer < level.depth; layer++) {
		rt.initialHistory[layer].resize(level.height);
		for (int row = 0; row < level.height; row++) {
			rt.initialHistory[layer][row].resize(level.width);
			for (int col = 0; col < level.width; col++) {
				rt.initialHistory[layer][row][col] =
					level.cells[layer][row][col].rotationHistory;
			}
		}
	}
}

void ResetLevel(GameRuntime& rt, LevelData& level) {
	for (int layer = 0; layer < level.depth; layer++)
		for (int row = 0; row < level.height; row++)
			for (int col = 0; col < level.width; col++) {
				level.cells[layer][row][col].rotationHistory = rt.initialHistory[layer][row][col];
				level.cells[layer][row][col].isConnected = false;
			}
	rt.boardChanged = true;
	rt.levelCompleted = false;
	rt.elapsedTime = 0.0f;
	rt.moveCount = 0;
	rt.selectedLayer = -1;
	rt.selectedRow = -1;
	rt.selectedCol = -1;
	rt.completeDelayTimer = 0.0f;   
}