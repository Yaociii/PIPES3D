#pragma once
#include "raylib.h"
#include "../core/pipe.h"

// 获取指定水源网络的主流动色 / 水源核心色 / 终端未亮色 / 终端点亮色
Color GetNetworkFlowColor(int networkId);
Color GetNetworkCoreColor(int networkId);
Color GetNetworkTerminalUnlitColor(int networkId);
Color GetNetworkTerminalLitColor(int networkId);

// 获取管道当前渲染主色（支持多源、冲突警报与选中提亮）
Color GetPipeDisplayColor(const Pipe& pipe, bool isSelected, int sourceNetwork, int terminalNetwork);
