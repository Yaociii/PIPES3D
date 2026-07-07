#include "raylib.h"
//hjx在此测试提交 26.7.7

int main()
{
    InitWindow(800, 600, "Pipes 3D - 配置测试");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("rayl", 200, 280, 30, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}