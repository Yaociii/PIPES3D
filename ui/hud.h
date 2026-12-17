#pragma once
#include "ui.h"
#include "../core/pipe.h"

struct HudAction {
    bool clickedHint    = false;
    bool clickedPause   = false;
    bool clickedRestart = false;
    bool mouseOverUI    = false;
};

// 绘制像素风格游戏 HUD（顶栏信息 + 提示/暂停/重置按钮 + 多层右侧层级透视面板 + 底栏模式与冲突提示）
HudAction DrawHUD(const LevelData& level, GameRuntime& rt);
