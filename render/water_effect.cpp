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
   
   //颜色混杂解决方案2
    switch (pipe.type) {
    case PipeType::STRAIGHT: return Color{ 100, 160, 130, 255 };  // 
    case PipeType::L_BEND:   return Color{ 90, 148, 120, 255 };  // 
    case PipeType::T_JUNC:   return Color{ 110, 170, 140, 255 };  // 
    case PipeType::CROSS:    return Color{ 80, 138, 112, 255};  // 
    default: return Color{ 95,155,125,255 };
    }
    

}