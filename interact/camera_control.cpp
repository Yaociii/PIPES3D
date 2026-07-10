#include "camera_control.h"
#include "input_handler.h"
#include "../level/level_manager.h"
#include "raylib.h"
#include "../render/pipe_model.h"

//默认设置长宽高
#define BLOCKSIZE 2.0f //方块长宽高
#define GRIDSIZE 2.0f  //网格长宽高

// 俯仰角限制：最大±85°，防止相机翻转
const float MAX_ALTITUDE = 85.0f * DEG2RAD;
const float MIN_ALTITUDE = -85.0f * DEG2RAD;

void CameraInit(OrbitCamera& cam,const LevelData& level)
{
    cam.target = Vector3{ 0, 0, 0 };
    // 根据网格大小自动计算初始距离，保证完整显示
    cam.distance = BLOCKSIZE * GRIDSIZE * 1.8f;
    // 初始视角：45度水平 + 35度俯视
    cam.azimuth = 45.0f * DEG2RAD;
    cam.altitude = 35.0f * DEG2RAD;

    cam.rotateSpeed = 0.003f;
    cam.zoomSpeed = 0.1f;
    cam.panSpeed = 0.08f;
    cam.minDistance = BLOCKSIZE * 2;
    cam.maxDistance = GRIDSIZE * BLOCKSIZE * 5;
    
    //开始渲染
    float halfTotalx = (level.width - 1) * BLOCKSIZE * 0.5f;
    float halfTotaly = (level.depth - 1) * BLOCKSIZE * 0.5f;
    float halfTotalz = (level.height - 1) * BLOCKSIZE * 0.5f;
    //渲染关卡
    for (int i = 0; i < level.width; i++) {   //x
        for (int j = 0; j < level.height; j++) { //y
            for (int k = 0; k < level.depth; k++) {  //z
                float x = i*BLOCKSIZE - halfTotalx;
                float z = j*BLOCKSIZE - halfTotalz;
                float y = k *BLOCKSIZE - halfTotaly;
                DrawPipeModel(level.cells[i][j][k].type,level.cells[i][j][k].rotationHistory,Vector3{x,y,z},BLOCKSIZE,RED,false,false);
            }
        }
    }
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
    if (InputIsKeyDown(KEY_W)) moveDir.z -= 1.0f;
    if (InputIsKeyDown(KEY_S)) moveDir.z += 1.0f;
    if (InputIsKeyDown(KEY_A)) moveDir.x += 1.0f;
    if (InputIsKeyDown(KEY_D)) moveDir.x -= 1.0f;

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