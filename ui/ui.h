#pragma once
#include <cstdio>
#include <cmath>
#include <string>
#include "raylib.h"
#include "i18n.h"
#include "font_manager.h"

// ===== 暖色系像素独立解谜风配色表 =====
const Color PX_BG_TOP       = { 252, 247, 236, 255 };
const Color PX_BG_BOT       = { 237, 226, 206, 255 };
const Color PX_CARD         = { 250, 244, 232, 248 };
const Color PX_CARD_ALT     = { 240, 231, 213, 255 };
const Color PX_BTN_IDLE     = { 244, 236, 220, 255 };
const Color PX_BTN_HOVER    = { 255, 250, 238, 255 };
const Color PX_BORDER       = { 74,  64,  54,  255 };
const Color PX_BEVEL_LIGHT  = { 255, 252, 245, 210 };
const Color PX_BEVEL_DARK   = { 212, 198, 174, 220 };
const Color PX_SHADOW       = { 132, 116, 94,  135 };
const Color PX_TEXT         = { 56,  48,  42,  255 };
const Color PX_TEXT_MUTED   = { 118, 106, 92,  255 };
const Color PX_MASK         = { 38,  32,  28,  155 };

const Color PX_BLUE         = { 42,  178, 240, 255 };
const Color PX_AMBER        = { 246, 134, 48,  255 };
const Color PX_VIOLET       = { 162, 98,  248, 255 };
const Color PX_GREEN        = { 54,  182, 124, 255 };
const Color PX_RED          = { 224, 68,  64,  255 };
const Color PX_GOLD         = { 244, 196, 62,  255 };

// 兼容旧宏名（映射到新配色）
const Color BG   = PX_BG_TOP;
const Color TEXT = PX_TEXT;
const Color MASK = PX_MASK;

// 响应式像素字号（自动取整为清晰像素倍数）
inline float PX_TITLE = 60.0f;
inline float PX_H1    = 36.0f;
inline float PX_H2    = 24.0f;
inline float PX_BODY  = 18.0f;
inline float PX_SMALL = 14.0f;

// 兼容旧字号变量
inline int LARGE  = 60;
inline int BIG    = 32;
inline int MIDDLE = 24;
inline int SMALL  = 16;

void UpdateFontSizes();

struct MenuButton {
    Rectangle rect;
    std::string text;
    int Size;
};

// ===== 像素风 UI 绘图原语 =====

// 带硬朗像素投影与内高光斜面的像素卡片面板（切角像素风）
inline void DrawPixelPanel(Rectangle r, Color fill = PX_CARD, Color border = PX_BORDER, int bw = 3, int shadowOff = 4) {
    int x = (int)std::round(r.x);
    int y = (int)std::round(r.y);
    int w = (int)std::round(r.width);
    int h = (int)std::round(r.height);

    if (shadowOff > 0) {
        DrawRectangle(x + shadowOff, y + shadowOff, w, h, PX_SHADOW);
    }
    // 主填充
    DrawRectangle(x, y, w, h, fill);
    // 左上像素内高光 + 右下内暗边
    DrawRectangle(x + bw, y + bw, w - bw * 2, bw, PX_BEVEL_LIGHT);
    DrawRectangle(x + bw, y + bw, bw, h - bw * 2, PX_BEVEL_LIGHT);
    DrawRectangle(x + bw, y + h - bw * 2, w - bw * 2, bw, PX_BEVEL_DARK);
    DrawRectangle(x + w - bw * 2, y + bw, bw, h - bw * 2, PX_BEVEL_DARK);

    // 阶梯切角像素外框
    DrawRectangle(x + bw, y, w - bw * 2, bw, border);
    DrawRectangle(x + bw, y + h - bw, w - bw * 2, bw, border);
    DrawRectangle(x, y + bw, bw, h - bw * 2, border);
    DrawRectangle(x + w - bw, y + bw, bw, h - bw * 2, border);
}

// 像素风格交互按钮（悬停高亮 + 按下下沉 2px）
inline bool DrawPixelButton(
    Rectangle rect,
    const char* label,
    float fontSize,
    bool primary = false,
    Color accentCol = PX_BLUE,
    bool disabled = false)
{
    Vector2 mouse = GetMousePosition();
    bool hovered = !disabled && CheckCollisionPointRec(mouse, rect);
    bool pressed = hovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    bool clicked = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    int sink = pressed ? 2 : 0;
    Rectangle drawR = { rect.x + sink, rect.y + sink, rect.width, rect.height };
    int shadow = pressed ? 1 : (hovered ? 5 : 4);

    Color fill = PX_BTN_IDLE;
    Color txtCol = PX_TEXT;
    Color border = PX_BORDER;

    if (disabled) {
        fill = Color{ 218, 210, 198, 255 };
        txtCol = PX_TEXT_MUTED;
        shadow = 2;
    } else if (primary) {
        fill = hovered ? Color{
            (unsigned char)std::min(255, accentCol.r + 18),
            (unsigned char)std::min(255, accentCol.g + 18),
            (unsigned char)std::min(255, accentCol.b + 18),
            255
        } : accentCol;
        txtCol = WHITE;
    } else if (hovered) {
        fill = PX_BTN_HOVER;
        border = accentCol;
    }

    DrawPixelPanel(drawR, fill, border, 3, shadow);

    Vector2 sz = MeasurePixelText(label, fontSize);
    float tx = drawR.x + (drawR.width - sz.x) * 0.5f;
    float ty = drawR.y + (drawR.height - sz.y) * 0.5f;
    if (primary && !disabled) {
        DrawPixelTextShadow(label, tx, ty, fontSize, txtCol, Color{ 40, 40, 48, 120 }, 1.5f);
    } else {
        DrawPixelText(label, tx, ty, fontSize, txtCol);
    }
    return clicked;
}

// 像素风小型胶囊徽章（用于教学/双源/三源/尺寸/已通关标签）
inline void DrawPixelBadge(Rectangle r, const char* label, float fontSize, Color bg, Color fg) {
    int x = (int)std::round(r.x), y = (int)std::round(r.y);
    int w = (int)std::round(r.width), h = (int)std::round(r.height);
    DrawRectangle(x + 2, y + 2, w, h, Color{ 90, 78, 64, 80 });
    DrawRectangle(x, y, w, h, bg);
    DrawRectangleLinesEx({ (float)x, (float)y, (float)w, (float)h }, 2.0f, PX_BORDER);

    Vector2 sz = MeasurePixelText(label, fontSize);
    DrawPixelText(label, x + (w - sz.x) * 0.5f, y + (h - sz.y) * 0.5f, fontSize, fg);
}

// 像素水滴小图标（用来表示 1/2/3 水源）
inline void DrawPixelDroplet(float cx, float cy, float unit, Color fill) {
    int u = std::max(2, (int)std::round(unit));
    int x = (int)std::round(cx);
    int y = (int)std::round(cy);
    // 像素化水滴轮廓
    DrawRectangle(x - u,     y - u * 2, u * 2, u,     PX_BORDER);
    DrawRectangle(x - u * 2, y - u,     u * 4, u * 2, PX_BORDER);
    DrawRectangle(x - u,     y + u,     u * 2, u,     PX_BORDER);
    // 内部水色
    DrawRectangle(x - u / 2, y - u * 2 + 1, u,         u,     fill);
    DrawRectangle(x - u,     y - u,         u * 2,     u * 2, fill);
    // 高光点
    DrawRectangle(x - u + 1, y - u + 1,     std::max(1, u / 2), std::max(1, u / 2), WHITE);
}

// 像素对勾图标
inline void DrawPixelCheck(float x, float y, float size, Color col) {
    float t = std::max(2.0f, size * 0.22f);
    DrawLineEx({ x + size * 0.15f, y + size * 0.52f }, { x + size * 0.42f, y + size * 0.80f }, t, col);
    DrawLineEx({ x + size * 0.42f, y + size * 0.80f }, { x + size * 0.86f, y + size * 0.22f }, t, col);
}
