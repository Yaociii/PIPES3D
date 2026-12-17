#include "pipe.h"
#include <queue>
#include <unordered_set>
#include <cmath>

namespace {

// 单位四元数乘法 q1 * q2 (x,y,z,w)
void QuatMul(const float a[4], const float b[4], float out[4]) {
    float x = a[3]*b[0] + a[0]*b[3] + a[1]*b[2] - a[2]*b[1];
    float y = a[3]*b[1] - a[0]*b[2] + a[1]*b[3] + a[2]*b[0];
    float z = a[3]*b[2] + a[0]*b[1] - a[1]*b[0] + a[2]*b[3];
    float w = a[3]*b[3] - a[0]*b[0] - a[1]*b[1] - a[2]*b[2];
    float len = std::sqrt(x*x + y*y + z*z + w*w);
    if (len > 1e-6f) {
        out[0] = x / len; out[1] = y / len; out[2] = z / len; out[3] = w / len;
    } else {
        out[0] = 0; out[1] = 0; out[2] = 0; out[3] = 1;
    }
}

uint8_t ApplyOpToMask(uint8_t mask, int op) {
    bool out[6];
    for (int i = 0; i < 6; ++i) out[i] = ((mask >> i) & 1) != 0;

    if (op == 0) { // Y轴逆时针 (+90 around +Y)
        bool tmp = out[(int)Direction::RIGHT];
        out[(int)Direction::RIGHT] = out[(int)Direction::FRONT];
        out[(int)Direction::FRONT] = out[(int)Direction::LEFT];
        out[(int)Direction::LEFT]  = out[(int)Direction::BACK];
        out[(int)Direction::BACK]  = tmp;
    } else if (op == 1) { // Y轴顺时针 (-90 around +Y)
        bool tmp = out[(int)Direction::RIGHT];
        out[(int)Direction::RIGHT] = out[(int)Direction::BACK];
        out[(int)Direction::BACK]  = out[(int)Direction::LEFT];
        out[(int)Direction::LEFT]  = out[(int)Direction::FRONT];
        out[(int)Direction::FRONT] = tmp;
    } else if (op == 2) { // X轴顺时针 (-90 around +X)
        bool tmp = out[(int)Direction::UP];
        out[(int)Direction::UP]    = out[(int)Direction::FRONT];
        out[(int)Direction::FRONT] = out[(int)Direction::DOWN];
        out[(int)Direction::DOWN]  = out[(int)Direction::BACK];
        out[(int)Direction::BACK]  = tmp;
    } else if (op == 3) { // X轴逆时针 (+90 around +X)
        bool tmp = out[(int)Direction::UP];
        out[(int)Direction::UP]    = out[(int)Direction::BACK];
        out[(int)Direction::BACK]  = out[(int)Direction::DOWN];
        out[(int)Direction::DOWN]  = out[(int)Direction::FRONT];
        out[(int)Direction::FRONT] = tmp;
    }

    uint8_t res = 0;
    for (int i = 0; i < 6; ++i) {
        if (out[i]) res |= (uint8_t)(1 << i);
    }
    return res;
}

uint8_t GetBaseMask(PipeType type) {
    uint8_t m = 0;
    switch (type) {
    case PipeType::EMPTY:
        break;
    case PipeType::STRAIGHT:
        m |= (1 << (int)Direction::RIGHT) | (1 << (int)Direction::LEFT);
        break;
    case PipeType::L_BEND:
        m |= (1 << (int)Direction::RIGHT) | (1 << (int)Direction::UP);
        break;
    case PipeType::T_JUNC:
        m |= (1 << (int)Direction::RIGHT) | (1 << (int)Direction::LEFT) | (1 << (int)Direction::UP);
        break;
    case PipeType::CROSS:
        m |= (1 << (int)Direction::RIGHT) | (1 << (int)Direction::LEFT)
           | (1 << (int)Direction::FRONT) | (1 << (int)Direction::BACK);
        break;
    case PipeType::TERMINAL:
        m |= (1 << (int)Direction::RIGHT);
        break;
    }
    return m;
}

} // namespace

// 定义管道接口方向
void Pipe::getInterfaces(bool out[6]) const {
    uint8_t m = getInterfaceMask();
    for (int i = 0; i < 6; ++i) {
        out[i] = ((m >> i) & 1) != 0;
    }
}

uint8_t Pipe::getInterfaceMask() const {
    uint8_t m = GetBaseMask(type);
    for (int op : rotationHistory) {
        m = ApplyOpToMask(m, op);
    }
    return m;
}

void Pipe::pushRotationAnimated(int op) {
    rotationHistory.push_back(op);

    // 与逻辑旋转相反的 90° 残差四元数，渲染时从残差平滑插值回单位四元数
    // op=0: +90Y -> inv -90Y; op=1: -90Y -> inv +90Y
    // op=2: -90X -> inv +90X; op=3: +90X -> inv -90X
    const float s = 0.70710678f; // sin(45 deg) == cos(45 deg)
    float invQ[4] = { 0, 0, 0, 1 };
    switch (op) {
    case 0: invQ[1] = -s; invQ[3] = s; break; // -90 around Y
    case 1: invQ[1] =  s; invQ[3] = s; break; // +90 around Y
    case 2: invQ[0] =  s; invQ[3] = s; break; // +90 around X
    case 3: invQ[0] = -s; invQ[3] = s; break; // -90 around X
    default: break;
    }

    float combined[4];
    QuatMul(invQ, animQuat, combined);
    for (int i = 0; i < 4; ++i) animQuat[i] = combined[i];
    animProgress = 0.0f;
}

std::vector<int> FindShortestRotationOps(PipeType type, const std::vector<int>& currentHistory, uint8_t targetMask) {
    Pipe tmp;
    tmp.type = type;
    tmp.rotationHistory = currentHistory;
    uint8_t startMask = tmp.getInterfaceMask();
    if (startMask == targetMask || targetMask == 0 || type == PipeType::EMPTY) {
        return {};
    }

    struct Node {
        uint8_t mask;
        std::vector<int> ops;
    };

    std::queue<Node> q;
    bool visited[64] = { false };
    visited[startMask] = true;
    q.push({ startMask, {} });

    while (!q.empty()) {
        Node cur = std::move(q.front());
        q.pop();

        for (int op = 0; op < 4; ++op) {
            uint8_t nextMask = ApplyOpToMask(cur.mask, op);
            if (nextMask == targetMask) {
                cur.ops.push_back(op);
                return cur.ops;
            }
            if (!visited[nextMask] && cur.ops.size() < 4) {
                visited[nextMask] = true;
                std::vector<int> nextOps = cur.ops;
                nextOps.push_back(op);
                q.push({ nextMask, std::move(nextOps) });
            }
        }
    }
    return {};
}
