#include "input_handler.h"

void InputUpdate()
{
    // 封装Raylib原生输入，后续扩展事件分发无需改业务代码
}

bool InputIsKeyDown(int key)
{
    return IsKeyDown(key);
}

bool InputIsKeyPressed(int key)
{
    return IsKeyPressed(key);
}

bool InputIsMouseButtonDown(int button)
{
    return IsMouseButtonDown(button);
}

Vector2 InputGetMouseDelta()
{
    return GetMouseDelta();
}

float InputGetMouseWheel()
{
    return GetMouseWheelMove();
}