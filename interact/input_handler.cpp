#include "input_handler.h"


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