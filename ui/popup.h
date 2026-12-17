#pragma once
#include "raylib.h"
#include "ui.h"

enum class PopupAction {
    NONE = 0,
    RESUME,
    RESTART,
    OPEN_RULE,
    NEXT_LEVEL,
    BACK_TO_SELECT,
    REPLAY,
    BACK_TO_MENU
};

// 暂停弹窗（新增随时打开规则图鉴入口）
PopupAction UIDrawPausePopup();

// 通关结算弹窗（支持显示提示次数与无尽关「再来一局」）
PopupAction UIDrawCompletePopup(float passTime, int moveCount, int hintCount, bool isEndless);
