#pragma once
#ifndef SELECT_H
#define SELECT_H
#include "raylib.h"
#include "../core/pipe.h"

// 绘制 30 关分章像素选关界面（带实时 3D 体素预览 + 5 连点撬锁崩解跳关动画）
// 返回选中关卡 0-based 索引（未选返回 -1）；若触发撬锁会实时修改并保存 progress
int UIDrawLevelSelect(PlayerProgress& progress, bool& backClicked);

// 退出程序时释放选关 3D 预览缓存
void SelectShutdown();

#endif
