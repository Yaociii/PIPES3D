#include "pipe_selection.h"
#include "input_handler.h"
#include "resource.h"
#include "../core/pipe.h"
bool swapMode = false;


// 内部工具函数：射线拾取，返回命中的最近方块索引（固定表面选中模式）
// 未命中返回{-1,-1,-1}
Vector3 GetSelected(Ray ray, const LevelData& level)
{
    Vector3 targetIndex = { -1.0f, -1.0f, -1.0f };
    float halfSize = CELL_SIZE / 2.0f;
    float minDistance = 100000.0f;

    // 世界空间整体半偏移
    float halfTotalX = (level.width - 1) * CELL_SIZE * 0.5f;
    float halfTotalY = (level.depth - 1) * CELL_SIZE * 0.5f;
    float halfTotalZ = (level.height - 1) * CELL_SIZE * 0.5f;

    // i=X(width)  k=Y(depth)  j=Z(height)
    for (int i = 0; i < level.width; i++)    // X
        for (int k = 0; k < level.depth; k++)    // Y
            for (int j = 0; j < level.height; j++)    // Z
            {
                float worldX = i * CELL_SIZE - halfTotalX;
                float worldY = k * CELL_SIZE - halfTotalY;
                float worldZ = j * CELL_SIZE - halfTotalZ;

                BoundingBox box = {
                    {worldX - halfSize, worldY - halfSize, worldZ - halfSize},
                    {worldX + halfSize, worldY + halfSize, worldZ + halfSize}
                };

                RayCollision collision = GetRayCollisionBox(ray, box);
                if (collision.hit && collision.distance < minDistance)
                {
                    minDistance = collision.distance;
                    targetIndex = { (float)i, (float)k, (float)j };
                }
            }
    return targetIndex;
}

void SelectionInit(Vector3& selectedIndex)
{
    selectedIndex = { -1.0f, -1.0f, -1.0f };
}

void SelectionUpdate(Vector3& selectedIndex, Camera3D rayCam, const LevelData& level)
{
    // 1. 鼠标左键持续拾取选中
    if (InputIsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        Ray ray = GetScreenToWorldRay(GetMousePosition(), rayCam);
        selectedIndex = GetSelected(ray, level);
    }

    // 无选中项直接退出
    if (selectedIndex.x < 0 || selectedIndex.y < 0 || selectedIndex.z < 0)
        return;
    if (InputIsKeyPressed(KEY_CAPS_LOCK)) {
        swapMode = !swapMode;
    }
   
    if(IsKeyReleased(KEY_CAPS_LOCK))
    {
        swapMode = !swapMode; // swapMode保证在caps_lock松开时也要变.
   
    }

    Vector3 nextIndex = selectedIndex;

    // ========== 小键盘方向移动==========
    if (InputIsKeyPressed(KEY_KP_9)) nextIndex.y -= 1;
    if (InputIsKeyPressed(KEY_KP_7)) nextIndex.y += 1;
    if (InputIsKeyPressed(KEY_KP_6)) nextIndex.x += 1;
    if (InputIsKeyPressed(KEY_KP_4)) nextIndex.x -= 1;
    if (InputIsKeyPressed(KEY_KP_8)) nextIndex.z -= 1;
    if (InputIsKeyPressed(KEY_KP_5)) nextIndex.z += 1;

    // ========== 新增：CapsLock开启后 QWE ASD 移动 ==========
    if (swapMode)
    {
        if (InputIsKeyPressed(KEY_Q)) nextIndex.y += 1;
        if (InputIsKeyPressed(KEY_W)) nextIndex.z -= 1;
        if (InputIsKeyPressed(KEY_E)) nextIndex.y -= 1;
        if (InputIsKeyPressed(KEY_A)) nextIndex.x -= 1;
        if (InputIsKeyPressed(KEY_S)) nextIndex.z += 1;
        if (InputIsKeyPressed(KEY_D)) nextIndex.x += 1;
    }

    // 校验
    bool validX = (nextIndex.x >= 0 && nextIndex.x < level.width);
    bool validY = (nextIndex.y >= 0 && nextIndex.y < level.depth);
    bool validZ = (nextIndex.z >= 0 && nextIndex.z < level.height);

    if (validX && validY && validZ)
    {
        selectedIndex = nextIndex;
    }
}

bool HandlePipeRotation(Vector3 selectedIndex, std::vector<int>& rotationHistory)
{
    bool rotated = false;
    // 0=Y轴顺时针，1=Y轴逆时针，2=X轴顺时针，3=X轴逆时针
    if (InputIsKeyPressed(KEY_LEFT))
    {
        rotationHistory.push_back(1);
        rotated = true;
    }
    if (InputIsKeyPressed(KEY_RIGHT))
    {
        rotationHistory.push_back(0);
        rotated = true;
    }
    if (InputIsKeyPressed(KEY_UP))
    {
        rotationHistory.push_back(2);
        rotated = true;
    }
    if (InputIsKeyPressed(KEY_DOWN))
    {
        rotationHistory.push_back(3);
        rotated = true;
    }
    return rotated;
}