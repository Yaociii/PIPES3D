#pragma once
#include "raylib.h"
#include "raymath.h"
#include "../core/pipe.h"

struct OrbitCamera {
    Vector3 target;          // 观察中心点
    float distance;          // 相机到目标的距离
    float azimuth;           // 水平旋转角（弧度）
    float altitude;          // 垂直俯仰角（弧度，限制±85°）
    float rotateSpeed;       // 鼠标旋转灵敏度
    float zoomSpeed;         // 滚轮缩放速度
    float panSpeed;          // 中键平移灵敏度
    float minDistance;       // 最小距离
    float maxDistance;       // 最大距离

    Vector2 lastMousePos;
    bool    initialized;
};

// 初始化相机，动态根据棋盘 3D 尺寸居中与定距（兼容 3x3x1 到 7x6x3 超大棋盘）
void CameraInit(OrbitCamera& cam, const LevelData& level);

// 每帧更新：右键旋转、滚轮缩放、中键(或 Shift+右键)平移
void CameraUpdate(OrbitCamera& cam, GameRuntime* rt = nullptr, bool mouseBlockedByUI = false);

// 转换为 Raylib Camera3D
Camera3D CameraGetRaylib(const OrbitCamera& cam);
