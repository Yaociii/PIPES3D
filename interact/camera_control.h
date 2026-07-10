#pragma once
#pragma once
#include "raylib.h"
#include "raymath.h"
#include "../level/level_manager.h"


struct OrbitCamera {
    Vector3 target;          // 观察中心点
    float distance;          // 相机到目标的距离
    float azimuth;           // 水平旋转角（弧度）
    float altitude;          // 垂直俯仰角（弧度，限制±85°）
    float rotateSpeed;       // 鼠标旋转灵敏度
    float zoomSpeed;         // 滚轮缩放速度
    float panSpeed;          // WASD平移速度
    float minDistance;       // 最小距离（防穿模）
    float maxDistance;       // 最大距离（防拉太远）

    Vector2 lastMousePos;    // 上一帧鼠标位置（内部状态）
    bool    initialized;     // 是否已初始化
};

// 初始化相机，自动适配网格大小居中
void CameraInit(OrbitCamera& cam, const LevelData& level);
// 每帧更新：处理右键旋转、滚轮缩放、WASD平移
void CameraUpdate(OrbitCamera& cam);
// 转换为Raylib原生Camera3D，供渲染/射线检测使用
Camera3D CameraGetRaylib(const OrbitCamera& cam);
