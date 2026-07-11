#include "pipe_selection.h"
#include "input_handler.h"
#include "resource.h"
#include "../core/pipe.h"

//caps_lock状态量
extern bool PressedCaps_lock = false;

// 内部工具函数：射线拾取，返回命中的最近方块索引（固定表面选中模式）
// 未命中返回{-1,-1,-1}
Vector3 GetSelected(Ray ray, const LevelData& level)
{
    Vector3 targetIndex = {-1,-1,-1};
    float halfSize = CELL_SIZE/ 2.0f;
    float minDistance = 100000.0f; // 只保留最近的命中（表面选中）
    float halfTotalx = (level.width - 1) * CELL_SIZE* 0.5f;
    float halfTotaly = (level.height- 1) * CELL_SIZE * 0.5f;
    float halfTotalz = (level.depth - 1) * CELL_SIZE * 0.5f;


    //循环检测
    for (int i = 0; i < level.width; i++) { //x
        for (int j = 0; j < level.depth; j++) { //z
            for (int k = 0; k < level.height; k++) { //y
                float x = i * CELL_SIZE - halfTotalx;
                float z = j * CELL_SIZE - halfTotalz;
                float y = k * CELL_SIZE - halfTotaly;
                BoundingBox box = {
                    {x - halfSize,y - halfSize,z - halfSize},
                    {x + halfSize,y + halfSize,z + halfSize}
                };
                RayCollision collision = GetRayCollisionBox(ray, box);
                // 只保留距离最近的命中方块
                if (collision.hit && collision.distance < minDistance)
                {
                    minDistance = collision.distance;
                    targetIndex = {(float)i,(float)k,(float)j};
                }
            }
        }
    }
    return targetIndex;
}

void SelectionInit(Vector3& selectedIndex)
{
    selectedIndex = {-1,-1,-1};
}

void SelectionUpdate(Vector3& selectedIndex, Camera3D rayCam, const LevelData& level)
{
    // 1. 鼠标左键拾取
    if (InputIsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        Ray ray = GetScreenToWorldRay(GetMousePosition(), rayCam);
        selectedIndex = GetSelected(ray,level);
    }

    // 2. 方向键移动选中光标（未选中时不响应；按住Shift时不移动，留给旋转功能）
    if (selectedIndex.x<0||selectedIndex.y<0||selectedIndex.z<0) return;

    Vector3 nextIndex = selectedIndex;
    
    //点击caps lock键,再按qweasd实现上下左右选中模块的移动
    if (InputIsKeyPressed(KEY_CAPS_LOCK)) {
        if (PressedCaps_lock)
            PressedCaps_lock = false;
        PressedCaps_lock = true;
    }

    if (InputIsKeyPressed(KEY_KP_9)||PressedCaps_lock&&InputIsKeyPressed(KEY_E))nextIndex.y -= 1;
    if (InputIsKeyPressed(KEY_KP_7)||PressedCaps_lock&&InputIsKeyPressed(KEY_Q)) nextIndex.y += 1;
    if (InputIsKeyPressed(KEY_KP_6)||PressedCaps_lock&&InputIsKeyPressed(KEY_D)) nextIndex.x += 1;
    if (InputIsKeyPressed(KEY_KP_5)||PressedCaps_lock&&InputIsKeyPressed(KEY_S)) nextIndex.z +=1;
    if (InputIsKeyPressed(KEY_KP_4)||PressedCaps_lock&&InputIsKeyPressed(KEY_A)) nextIndex.x -= 1;
    if (InputIsKeyPressed(KEY_KP_8)||PressedCaps_lock && InputIsKeyPressed(KEY_W)) nextIndex.z -= 1;

    // 边界校验，合法才更新
    if (nextIndex.x >= 0 && nextIndex.y < level.height &&nextIndex.x < level.width && nextIndex.y >=0 &&nextIndex.z >=0 && nextIndex.z < level.depth)
    {
        selectedIndex = nextIndex;
    }
}

bool HandlePipeRotation(Vector3 selectedIndex, std::vector<int>& rotationHistory)
{
    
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