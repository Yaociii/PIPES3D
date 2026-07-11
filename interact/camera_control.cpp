#include "input_handler.h"
#include "../level/level_manager.h"
#include "raylib.h"
#include "../render/renderer.h"
#include "../core/pipe.h"
#include "../interact/camera_control.h"
#include "pipe_selection.h"


// 俯仰角限制：最大±85°，防止相机翻转
const float MAX_ALTITUDE = 85.0f * DEG2RAD;
const float MIN_ALTITUDE = -85.0f * DEG2RAD;

void CameraInit(OrbitCamera& cam,const LevelData& level)
{
    cam.target = Vector3{ 0, 0, 0 };
    // 根据网格大小自动计算初始距离，保证完整显示
    cam.distance = CELL_SIZE* CELL_SIZE * 1.8f;
    // 初始视角：45度水平 + 35度俯视
    cam.azimuth = 45.0f * DEG2RAD;
    cam.altitude = 35.0f * DEG2RAD;

    cam.rotateSpeed = 0.003f;
    cam.zoomSpeed = 0.1f;
    cam.panSpeed = 0.08f;
    cam.minDistance = CELL_SIZE * 2;
    cam.maxDistance = CELL_SIZE * CELL_SIZE * 5;

}

void CameraUpdate(OrbitCamera& cam)
{
    // 1. 右键拖动：旋转视角
    if (InputIsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        Vector2 delta = InputGetMouseDelta();
        cam.azimuth -= delta.x * cam.rotateSpeed;
        cam.altitude -= delta.y * cam.rotateSpeed;

        // 俯仰角限幅，杜绝上下翻转
        if (cam.altitude > MAX_ALTITUDE) cam.altitude = MAX_ALTITUDE;
        if (cam.altitude < MIN_ALTITUDE) cam.altitude = MIN_ALTITUDE;
    }

    // 2. 滚轮：缩放
    float wheel = InputGetMouseWheel();
    if (wheel != 0)
    {
        cam.distance *= (1.0f - wheel * cam.zoomSpeed);
        cam.distance = Clamp(cam.distance, cam.minDistance, cam.maxDistance);
    }

    // 3. WASD：水平平移视角中心
    Vector3 moveDir = { 0 };
    if (InputIsKeyDown(KEY_W)&&!PressedCaps_lock) moveDir.z -= 1.0f;
    if (InputIsKeyDown(KEY_S)&&!PressedCaps_lock) moveDir.z += 1.0f;
    if (InputIsKeyDown(KEY_A)&&!PressedCaps_lock) moveDir.x += 1.0f;
    if (InputIsKeyDown(KEY_D)&&!PressedCaps_lock) moveDir.x -= 1.0f;

    if (Vector3Length(moveDir) > 0.001f)
    {
        moveDir = Vector3Normalize(moveDir);
        // 计算水平前方向量(只在水平面移动）,但是通过上面的右键拖动实现一个视角转换
        Vector3 forward = { sinf(cam.azimuth), 0, cosf(cam.azimuth) };
        Vector3 right = Vector3CrossProduct(forward, Vector3{ 0,1,0 });

        // 平移目标点，相机整体跟随
        cam.target = Vector3Add(cam.target, Vector3Scale(forward, moveDir.z * cam.panSpeed));
        cam.target = Vector3Add(cam.target, Vector3Scale(right, moveDir.x * cam.panSpeed));
    }
}

Camera3D CameraGetRaylib(const OrbitCamera& cam)
{
    Camera3D rayCam = { 0 };
    rayCam.target = cam.target;
    rayCam.fovy = 45.0f;
    rayCam.up = Vector3{ 0, 1, 0 };
    rayCam.projection = CAMERA_PERSPECTIVE;

    // 球坐标转世界坐标，计算相机位置
    float x = cam.distance * cosf(cam.altitude) * sinf(cam.azimuth);
    float y = cam.distance * sinf(cam.altitude);
    float z = cam.distance * cosf(cam.altitude) * cosf(cam.azimuth);
    rayCam.position = Vector3Add(cam.target, Vector3{ x, y, z });

    return rayCam;
}