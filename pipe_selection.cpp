#include "pipe_selection.h"
#include "input_handler.h"
#include "resource.h"
#include "pipe.h"

// 全局网格与渲染配置
#define GRID_SIZE 4
#define BLOCK_SIZE 2.0f
#define GAP 0.05f

// 内部工具函数：射线拾取，返回命中的最近方块索引（固定表面选中模式）
// 未命中返回-1
static int GetSelectedGridIndex(Ray ray, Vector3 positions[], int totalCount, float blockSize)
{
    int targetIndex = -1;
    float halfSize = blockSize / 2.0f;
    float minDistance = 100000.0f; // 只保留最近的命中（表面选中）

    for (int i = 0; i < totalCount; i++)
    {
        Vector3 center = positions[i];
        BoundingBox box = BoundingBox{
            Vector3{center.x - halfSize, center.y - halfSize, center.z - halfSize},
            Vector3{center.x + halfSize, center.y + halfSize, center.z + halfSize}
        };
        RayCollision collision = GetRayCollisionBox(ray, box);

        // 只保留距离最近的命中方块
        if (collision.hit && collision.distance < minDistance)
        {
            minDistance = collision.distance;
            targetIndex = i;
        }
    }
    return targetIndex;
}

void SelectionInit(int& selectedIndex)
{
    selectedIndex = -1;
}

void SelectionUpdate(int& selectedIndex, Camera3D rayCam, Vector3 positions[], int totalBlocks, float blockSize)
{
    // 1. 鼠标左键拾取（去掉Shift切换逻辑，固定表面选中）
    if (InputIsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        Ray ray = GetScreenToWorldRay(GetMousePosition(), rayCam);
        selectedIndex = GetSelectedGridIndex(ray, positions, totalBlocks, blockSize);
    }

    // 2. 方向键移动选中光标（未选中时不响应；按住Shift时不移动，留给旋转功能）
    if (selectedIndex < 0) return;

    int nextIndex = selectedIndex;
    const int stepLayer = GRID_SIZE * GRID_SIZE; // 跨层步长

    if (InputIsKeyPressed(KEY_UP) && !InputIsKeyDown(KEY_LEFT_SHIFT)) nextIndex += 1;
    if (InputIsKeyPressed(KEY_DOWN) && !InputIsKeyDown(KEY_LEFT_SHIFT)) nextIndex -= 1;
    if (InputIsKeyPressed(KEY_LEFT) && !InputIsKeyDown(KEY_LEFT_SHIFT)) nextIndex -= stepLayer;
    if (InputIsKeyPressed(KEY_RIGHT) && !InputIsKeyDown(KEY_LEFT_SHIFT)) nextIndex += stepLayer;

    // 边界校验，合法才更新
    if (nextIndex >= 0 && nextIndex < totalBlocks)
    {
        selectedIndex = nextIndex;
    }
}

bool HandlePipeRotation(int selectedIndex, std::vector<int>& rotationHistory)
{
    if (selectedIndex < 0) return false;
    if (!InputIsKeyDown(KEY_LEFT_SHIFT)) return false; // 按住Shift+方向键才触发旋转

    bool rotated = false;
    // 0=Y轴顺时针，1=Y轴逆时针，2=X轴顺时针，3=X轴逆时针
    if (InputIsKeyPressed(KEY_LEFT)) {
        rotationHistory.push_back(1);
        rotated = true;
    }
    if (InputIsKeyPressed(KEY_RIGHT)) {
        rotationHistory.push_back(0);
        rotated = true;
    }
    if (InputIsKeyPressed(KEY_UP)) {
        rotationHistory.push_back(2);
        rotated = true;
    }
    if (InputIsKeyPressed(KEY_DOWN)) {
        rotationHistory.push_back(3);
        rotated = true;
    }

    return rotated;
}