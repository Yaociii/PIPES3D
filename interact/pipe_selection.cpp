#include "pipe_selection.h"
#include "input_handler.h"
#include "../core/pipe.h"
#include <algorithm>
#include <cmath>

bool swapMode = false;

namespace {

struct RayHitCell {
    Vector3 idx;
    float dist;
};

Vector2 g_lastClickPos = { -9999.0f, -9999.0f };

std::vector<RayHitCell> GetRayHitPipes(Ray ray, const LevelData& level, int layerFilter)
{
    std::vector<RayHitCell> hits;
    float halfSize = CELL_SIZE * 0.44f; // 略收紧包围盒，点击斜角内部管更精准
    float halfTotalX = (level.width  - 1) * CELL_SIZE * 0.5f;
    float halfTotalZ = (level.height - 1) * CELL_SIZE * 0.5f;

    for (int i = 0; i < level.width; i++) {
        for (int k = 0; k < level.depth; k++) {
            // 层级透视开启时，隐藏的上层允许鼠标直接穿透
            if (layerFilter >= 0 && k > layerFilter) continue;

            for (int j = 0; j < level.height; j++) {
                // 跳过空格子，彻底避免外层空格挡住内部管道！
                if (!isPipe(level.cells[k][j][i].type)) continue;

                float worldX = i * CELL_SIZE - halfTotalX;
                float worldY = k * CELL_SIZE + CELL_SIZE * 0.5f;
                float worldZ = j * CELL_SIZE - halfTotalZ;
                BoundingBox box = {
                    { worldX - halfSize, worldY - halfSize, worldZ - halfSize },
                    { worldX + halfSize, worldY + halfSize, worldZ + halfSize }
                };

                RayCollision collision = GetRayCollisionBox(ray, box);
                if (collision.hit) {
                    hits.push_back({ { (float)i, (float)k, (float)j }, collision.distance });
                }
            }
        }
    }

    std::sort(hits.begin(), hits.end(), [](const RayHitCell& a, const RayHitCell& b) {
        return a.dist < b.dist;
    });
    return hits;
}

} // namespace

void SelectionInit(Vector3& selectedIndex)
{
    selectedIndex = { -1.0f, -1.0f, -1.0f };
    swapMode = false;
    g_lastClickPos = { -9999.0f, -9999.0f };
}

void SelectionUpdate(Vector3& selectedIndex, Camera3D rayCam, const LevelData& level, GameRuntime& rt, bool mouseBlockedByUI)
{
    // 同步模式标记
    swapMode = rt.precisionSelectMode;

    // 1. 层级透视快捷键（仅多层关卡生效：0=全部，1~4=仅显示到第 N 层）
    if (level.depth >= 2) {
        if (InputIsKeyPressed(KEY_ZERO)) {
            if (rt.layerFilter != -1) {
                rt.layerFilter = -1;
                rt.tutRestoredAllLayers = true;
            }
        }
        const int layerKeys[4] = { KEY_ONE, KEY_TWO, KEY_THREE, KEY_FOUR };
        for (int k = 0; k < 4 && k < level.depth; ++k) {
            if (InputIsKeyPressed(layerKeys[k])) {
                rt.layerFilter = k;
                rt.tutUsedLayerSlice = true;
            }
        }
    }

    // 2. 鼠标左键单击拾取（自动跳过空格 + 同位置重复点击穿透选后方内部管）
    if (!mouseBlockedByUI && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mpos = GetMousePosition();
        Ray ray = GetScreenToWorldRay(mpos, rayCam);
        auto hits = GetRayHitPipes(ray, level, rt.layerFilter);

        if (hits.empty()) {
            selectedIndex = { -1.0f, -1.0f, -1.0f };
            g_lastClickPos = { -9999.0f, -9999.0f };
        } else {
            float dx = mpos.x - g_lastClickPos.x;
            float dy = mpos.y - g_lastClickPos.y;
            bool sameSpot = (dx * dx + dy * dy) <= (16.0f * 16.0f);

            int chosenIdx = 0;
            if (sameSpot && hits.size() > 1 && selectedIndex.x >= 0) {
                for (size_t hi = 0; hi < hits.size(); ++hi) {
                    if ((int)hits[hi].idx.x == (int)selectedIndex.x &&
                        (int)hits[hi].idx.y == (int)selectedIndex.y &&
                        (int)hits[hi].idx.z == (int)selectedIndex.z) {
                        chosenIdx = static_cast<int>((hi + 1) % hits.size());
                        rt.tutUsedClickThrough = true;
                        break;
                    }
                }
            }

            selectedIndex = hits[chosenIdx].idx;
            g_lastClickPos = mpos;
            rt.tutSelectedPipe = true;
        }
    }

    // 3. 单击 CapsLock 切换精选模式（彻底修复旧版按住松开翻转的 Bug）
    if (InputIsKeyPressed(KEY_CAPS_LOCK)) {
        swapMode = !swapMode;
        rt.precisionSelectMode = swapMode;
        if (swapMode) {
            rt.tutUsedPrecisionMode = true;
            // 若当前尚未选中任何格子，自动定位到主水源方便立刻键盘移动
            if (selectedIndex.x < 0) {
                selectedIndex = {
                    (float)level.source.col,
                    (float)level.source.layer,
                    (float)level.source.row
                };
                rt.tutSelectedPipe = true;
            }
        }
    }

    // 4. 精选模式下：WASD+QE 与小键盘 46/85/79 移动 3D 光标
    if (!swapMode) return;
    if (selectedIndex.x < 0 || selectedIndex.y < 0 || selectedIndex.z < 0) return;

    Vector3 nextIndex = selectedIndex;

    if (InputIsKeyPressed(KEY_Q) || InputIsKeyPressed(KEY_KP_7)) nextIndex.y += 1;
    if (InputIsKeyPressed(KEY_E) || InputIsKeyPressed(KEY_KP_9)) nextIndex.y -= 1;
    if (InputIsKeyPressed(KEY_D) || InputIsKeyPressed(KEY_KP_6)) nextIndex.x += 1;
    if (InputIsKeyPressed(KEY_A) || InputIsKeyPressed(KEY_KP_4)) nextIndex.x -= 1;
    if (InputIsKeyPressed(KEY_W) || InputIsKeyPressed(KEY_KP_8)) nextIndex.z -= 1;
    if (InputIsKeyPressed(KEY_S) || InputIsKeyPressed(KEY_KP_5)) nextIndex.z += 1;

    bool validX = (nextIndex.x >= 0 && nextIndex.x < level.width);
    bool validY = (nextIndex.y >= 0 && nextIndex.y < level.depth);
    bool validZ = (nextIndex.z >= 0 && nextIndex.z < level.height);

    if (validX && validY && validZ &&
        ((int)nextIndex.x != (int)selectedIndex.x ||
         (int)nextIndex.y != (int)selectedIndex.y ||
         (int)nextIndex.z != (int)selectedIndex.z))
    {
        selectedIndex = nextIndex;
        rt.tutMovedPrecisionCursor = true;
    }
}

bool HandlePipeRotation(Vector3 selectedIndex, Pipe& pipe, bool precisionMode)
{
    if (selectedIndex.x < 0 || !isPipe(pipe.type)) return false;

    bool rotated = false;
    // 方向键在任意模式下均可旋转（精选模式下左手移动选框、右手方向键立刻转管）
    if (InputIsKeyPressed(KEY_LEFT))  { pipe.pushRotationAnimated(1); rotated = true; }
    if (InputIsKeyPressed(KEY_RIGHT)) { pipe.pushRotationAnimated(0); rotated = true; }
    if (InputIsKeyPressed(KEY_UP))    { pipe.pushRotationAnimated(2); rotated = true; }
    if (InputIsKeyPressed(KEY_DOWN))  { pipe.pushRotationAnimated(3); rotated = true; }

    // 默认旋转模式：左手 WASD + 右手小键盘 4685 均可直接旋转
    if (!precisionMode) {
        if (InputIsKeyPressed(KEY_A) || InputIsKeyPressed(KEY_KP_4)) { pipe.pushRotationAnimated(1); rotated = true; }
        if (InputIsKeyPressed(KEY_D) || InputIsKeyPressed(KEY_KP_6)) { pipe.pushRotationAnimated(0); rotated = true; }
        if (InputIsKeyPressed(KEY_W) || InputIsKeyPressed(KEY_KP_8)) { pipe.pushRotationAnimated(2); rotated = true; }
        if (InputIsKeyPressed(KEY_S) || InputIsKeyPressed(KEY_KP_5)) { pipe.pushRotationAnimated(3); rotated = true; }
    }

    return rotated;
}
