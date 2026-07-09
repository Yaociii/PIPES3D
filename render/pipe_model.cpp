#include "pipe_model.h"
#include <cstdio>
#include <vector>  

// 获取6方向接口（调用 pipe.h 的 getInterfaces）
static void GetInterfaces(PipeType type, const std::vector<int>& rotationHistory, bool out[6]) {
    Pipe temp;
    temp.type = type;
    temp.rotationHistory = rotationHistory;
    temp.getInterfaces(out);
}

void DrawPipeModel(PipeType type, const std::vector<int>& rotationHistory,
    Vector3 worldPos, float cellSize, Color color, bool selected,bool isSource)
{
    float halfSize = cellSize * 0.5f;
    float radius = cellSize * 0.2f;
    float ballR = cellSize * 0.3f;

    //1. 画管道主体（根据接口方向画圆柱）
    bool faces[6];
    GetInterfaces(type, rotationHistory, faces);

    // 方向向量映射
    Vector3 dirs[6] = {
        { 1, 0, 0 },   // RIGHT
        {-1, 0, 0 },   // LEFT
        { 0, 1, 0 },   // UP
        { 0,-1, 0 },   // DOWN
        { 0, 0, 1 },   // FRONT
        { 0, 0,-1 }    // BACK
    };

    // 绘制每个方向上的管道段
    if (type == PipeType::EMPTY) {
        // EMPTY 不画任何东西
        return;
    }

    for (int i = 0; i < 6; i++) {
        if (!faces[i]) continue;
        Vector3 start = worldPos;
        Vector3 end = {
            worldPos.x + dirs[i].x * halfSize,
            worldPos.y + dirs[i].y * halfSize,
            worldPos.z + dirs[i].z * halfSize
        };
        DrawCylinderEx(start, end, radius, radius, 6, color);
    }

    //2. 画中心球体（连接节点
    if (isSource){
        color = RED;
        }
    DrawSphere(worldPos, ballR, color);

    //3. 如果是终端管，画封盖
    if (type == PipeType::TERMINAL) {
        // 找到唯一接口方向
        for (int i = 0; i < 6; i++) {
            if (faces[i]) {
                Vector3 capPos = {
                    worldPos.x + dirs[i].x * halfSize,
                    worldPos.y + dirs[i].y * halfSize,
                    worldPos.z + dirs[i].z * halfSize
                };
                DrawSphere(capPos, radius * 0.8f, color);
                break;
            }
        }
    }

    //4. 选中高亮线框（始终在最后绘制，覆盖在上面）
    if (selected) {
        DrawCubeWires(worldPos, cellSize, cellSize, cellSize, { 255, 255, 255, 200 });
    }
}