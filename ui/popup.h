#pragma once
#pragma once
#include "raylib.h"
#include "ui.h"
// 弹窗界面
enum class PopupAction {
    NONE = 0,
    RESUME,         // 继续游戏
    RESTART,        // 重置本关
    NEXT_LEVEL,     // 下一关
    REPLAY,         // 重玩本关
    BACK_TO_MENU, // 返回主菜单
    BACK_TO_LEVEL_SELECT //返回关卡选择
};

// 暂停弹窗
PopupAction UIDrawPausePopup();
// 通关弹窗
PopupAction UIDrawCompletePopup(float passTime, int moveCount);