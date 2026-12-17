#include "camera_control.h"
#include "input_handler.h"
#include <cmath>
#include <algorithm>

namespace {
const float MAX_ALTITUDE = 85.0f * DEG2RAD;
const float MIN_ALTITUDE = -85.0f * DEG2RAD;
}

void CameraInit(OrbitCamera& cam, const LevelData& level)
{
    // 将观察中心精准置于 3D 棋盘体积中心
    float centerY = level.depth * CELL_SIZE * 0.5f;
    cam.target = Vector3{ 0.0f, centerY, 0.0f };

    // 按棋盘外接球半径动态计算初始距离和缩放边界，确保 7x6x3 超大关同样完整舒展
    float spanX = static_cast<float>(std::max(1, level.width))  * CELL_SIZE;
    float spanY = static_cast<float>(std::max(1, level.depth))  * CELL_SIZE;
    float spanZ = static_cast<float>(std::max(1, level.height)) * CELL_SIZE;
    float radius = 0.5f * std::sqrt(spanX * spanX + spanY * spanY + spanZ * spanZ);

    cam.distance    = std::max(7.6f, radius * 2.15f);
    cam.azimuth     = 40.0f * DEG2RAD;
    cam.altitude    = 36.0f * DEG2RAD;
    cam.rotateSpeed = 0.0055f;
    cam.zoomSpeed   = 0.11f;
    cam.panSpeed    = 0.0022f;
    cam.minDistance = std::max(3.6f, radius * 0.65f);
    cam.maxDistance = std::max(26.0f, radius * 4.8f);
    cam.lastMousePos = { 0, 0 };
    cam.initialized = true;
}

void CameraUpdate(OrbitCamera& cam, GameRuntime* rt, bool mouseBlockedByUI)
{
    if (mouseBlockedByUI) return;

    bool shiftDown = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    Vector2 delta = InputGetMouseDelta();

    // 1. 右键拖动（未按 Shift）：轨道旋转视角
    if (InputIsMouseButtonDown(MOUSE_BUTTON_RIGHT) && !shiftDown)
    {
        if (std::fabs(delta.x) > 0.1f || std::fabs(delta.y) > 0.1f) {
            cam.azimuth  -= delta.x * cam.rotateSpeed;
            cam.altitude += delta.y * cam.rotateSpeed;
            if (cam.altitude > MAX_ALTITUDE) cam.altitude = MAX_ALTITUDE;
            if (cam.altitude < MIN_ALTITUDE) cam.altitude = MIN_ALTITUDE;
            if (rt && (std::fabs(delta.x) + std::fabs(delta.y) > 2.0f)) {
                rt->tutOrbitedCam = true;
            }
        }
    }

    // 2. 鼠标中键拖动 或 Shift+右键拖动：平移观察中心
    if (InputIsMouseButtonDown(MOUSE_BUTTON_MIDDLE) || (InputIsMouseButtonDown(MOUSE_BUTTON_RIGHT) && shiftDown))
    {
        if (std::fabs(delta.x) > 0.1f || std::fabs(delta.y) > 0.1f) {
            float scale = cam.distance * cam.panSpeed;
            Vector3 right = { std::cosf(cam.azimuth), 0.0f, -std::sinf(cam.azimuth) };
            Vector3 forwardFlat = { -std::sinf(cam.azimuth), 0.0f, -std::cosf(cam.azimuth) };
            cam.target = Vector3Add(cam.target, Vector3Scale(right, -delta.x * scale));
            cam.target = Vector3Add(cam.target, Vector3Scale(forwardFlat, delta.y * scale));
            if (rt && (std::fabs(delta.x) + std::fabs(delta.y) > 2.0f)) {
                rt->tutPannedCam = true;
            }
        }
    }

    // 3. 滚轮：缩放
    float wheel = InputGetMouseWheel();
    if (wheel != 0.0f)
    {
        cam.distance *= (1.0f - wheel * cam.zoomSpeed);
        cam.distance = Clamp(cam.distance, cam.minDistance, cam.maxDistance);
        if (rt) rt->tutZoomedCam = true;
    }
}

Camera3D CameraGetRaylib(const OrbitCamera& cam)
{
    Camera3D rayCam = { 0 };
    rayCam.target = cam.target;
    rayCam.fovy = 50.0f;
    rayCam.up = Vector3{ 0, 1, 0 };
    rayCam.projection = CAMERA_PERSPECTIVE;

    float x = cam.distance * std::cosf(cam.altitude) * std::sinf(cam.azimuth);
    float y = cam.distance * std::sinf(cam.altitude);
    float z = cam.distance * std::cosf(cam.altitude) * std::cosf(cam.azimuth);
    rayCam.position = Vector3Add(cam.target, Vector3{ x, y, z });

    return rayCam;
}
