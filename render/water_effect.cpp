// render/water_effect.cpp
#include "water_effect.h"

Color GetPipeDisplayColor(const Pipe& pipe, bool isSelected,bool isSource) {
    // 终端管未连通 → 绿色闪烁
    
    if (isSelected) {
        // 用时间做简单的闪烁
        float t = (float)GetTime();
        float brightness = 0.6f + 0.4f * sinf(t * 3.0f);
        return Color{ 50, (unsigned char)(255 * brightness),50,  255 };
    }
    if (isSource) {
        return SKYBLUE;
    }
    

    //终点黄色
    if (pipe.type == PipeType::TERMINAL && !pipe.isConnected)
    {
        return YELLOW;
    }

    if (pipe.isConnected) {
        return SKYBLUE;
    }

    // 未连通 → 灰色
    return GRAY;
}