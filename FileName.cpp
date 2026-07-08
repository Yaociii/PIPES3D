#include "raylib.h"

int main()
{
    InitWindow(800, 600, "Pipes 3D - 配置测试");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("raylib success", 200, 280, 30, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}