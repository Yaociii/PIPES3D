#include "water_effect.h"
#include <cmath>

namespace {

Color LerpCol(Color a, Color b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return Color{
        static_cast<unsigned char>(a.r + (b.r - a.r) * t),
        static_cast<unsigned char>(a.g + (b.g - a.g) * t),
        static_cast<unsigned char>(a.b + (b.b - a.b) * t),
        static_cast<unsigned char>(a.a + (b.a - a.a) * t)
    };
}

} // namespace

Color GetNetworkFlowColor(int networkId) {
    float t = static_cast<float>(GetTime());
    float pulse = 0.5f + 0.5f * std::sinf(t * 3.2f);
    switch (networkId % 3) {
        case 0: return LerpCol({ 42, 178, 240, 255 }, { 92, 214, 255, 255 }, pulse * 0.45f); // 清澈天蓝
        case 1: return LerpCol({ 246, 134, 48, 255 }, { 255, 178, 86, 255 }, pulse * 0.45f); // 暖阳琥珀
        default: return LerpCol({ 162, 98, 248, 255 }, { 202, 146, 255, 255 }, pulse * 0.45f); // 秘境紫罗兰
    }
}

Color GetNetworkCoreColor(int networkId) {
    switch (networkId % 3) {
        case 0: return { 20, 122, 206, 255 };
        case 1: return { 216, 82, 28, 255 };
        default: return { 116, 52, 212, 255 };
    }
}

Color GetNetworkTerminalUnlitColor(int networkId) {
    switch (networkId % 3) {
        case 0: return { 244, 204, 86, 255 };   // 单源/蓝源未亮终端保留经典暖金灯色，易辨识
        case 1: return { 248, 152, 96, 255 };   // 橙源未亮终端：浅珊瑚橙
        default: return { 196, 152, 248, 255 }; // 紫源未亮终端：浅丁香紫
    }
}

Color GetNetworkTerminalLitColor(int networkId) {
    float t = static_cast<float>(GetTime());
    float pulse = 0.5f + 0.5f * std::sinf(t * 4.5f);
    switch (networkId % 3) {
        case 0: return LerpCol({ 56, 224, 208, 255 }, { 142, 248, 236, 255 }, pulse * 0.5f);
        case 1: return LerpCol({ 255, 204, 68, 255 }, { 255, 236, 140, 255 }, pulse * 0.5f);
        default: return LerpCol({ 218, 132, 255, 255 }, { 246, 198, 255, 255 }, pulse * 0.5f);
    }
}

Color GetPipeDisplayColor(const Pipe& pipe, bool isSelected, int sourceNetwork, int terminalNetwork) {
    float t = static_cast<float>(GetTime());

    // 异色水网冲突：鲜明警示红脉动
    if (pipe.hasConflict) {
        float flash = 0.5f + 0.5f * std::sinf(t * 9.0f);
        return LerpCol({ 220, 48, 56, 255 }, { 255, 118, 112, 255 }, flash);
    }

    Color base = { 108, 136, 128, 255 };

    if (sourceNetwork >= 0) {
        base = GetNetworkFlowColor(sourceNetwork);
    } else if (pipe.isConnected && pipe.connectedNetwork >= 0) {
        if (terminalNetwork >= 0 && pipe.connectedNetwork == terminalNetwork) {
            base = GetNetworkTerminalLitColor(terminalNetwork);
        } else {
            base = GetNetworkFlowColor(pipe.connectedNetwork);
        }
    } else if (terminalNetwork >= 0) {
        base = GetNetworkTerminalUnlitColor(terminalNetwork);
    } else {
        // 未连通陶瓷体素灰绿（按管型微调明度，增强空间辨识度）
        switch (pipe.type) {
            case PipeType::STRAIGHT: base = { 114, 146, 138, 255 }; break;
            case PipeType::L_BEND:   base = { 98,  130, 124, 255 }; break;
            case PipeType::T_JUNC:   base = { 126, 158, 148, 255 }; break;
            case PipeType::CROSS:    base = { 86,  118, 114, 255 }; break;
            default:                 base = { 108, 140, 132, 255 }; break;
        }
    }

    // 选中时保留管道本色并轻微提亮（不再覆盖成刺眼荧光绿）
    if (isSelected) {
        float lift = 0.20f + 0.08f * std::sinf(t * 5.0f);
        base = LerpCol(base, { 255, 252, 240, 255 }, lift);
    }

    return base;
}
