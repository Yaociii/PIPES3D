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
    Vector3 worldPos, float cellSize, Color color, bool selected, bool isSource)
{
    float halfSize = cellSize * 0.5f;
    float radius = cellSize * 0.1f;
    float ballR = cellSize * 0.2f;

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
        //选中
        if (selected) DrawCube(worldPos, cellSize, cellSize, cellSize,
            Color{
            0, 0, 0, 50
            });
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
        //颜色混杂解决方案3  描边
        DrawCylinderWiresEx(start, end, radius, radius, 6, Color{ 30, 30, 40, 200 });

    }

    //2. 画中心球体（连接节点
    if (isSource) {
        color = RED;
    }
    DrawSphere(worldPos, ballR, color);
    //颜色混杂解决方案3  描边
    DrawSphereWires(worldPos, ballR, 12, 4, Color{ 30, 30, 40, 200 });


    //4. 选中（始终在最后绘制，覆盖在上面）
    if (selected) DrawCube(worldPos, cellSize, cellSize, cellSize,
        Color{
        0, 0, 0, 50
        });
}