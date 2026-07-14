#pragma once
#pragma once
#include "raylib.h"
#include "ui.h"
// 弹窗界面
enum class PopupAction{
    NONE = 0,
    RESUME,         // 继续
    RESTART,        // 重置
    NEXT_LEVEL,     // 下一关
    BACK_TO_SELECT,//返回选关
    REPLAY,         // 重玩本关
    BACK_TO_MENU    // 返回选关界面
};

// 暂停弹窗，返回相应界面
PopupAction UIDrawPausePopup();

// 通关弹窗，返回相应界面
PopupAction UIDrawCompletePopup(float passTime, int moveCount);