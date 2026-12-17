#include "pipe_model.h"
#include "water_effect.h"
#include "raymath.h"
#include "rlgl.h"
#include <cmath>

namespace {

Shader g_voxelShader = { 0 };
int g_locGlow = -1;
int g_locLightDir = -1;
Mesh g_cubeMesh = { 0 };
Material g_voxelMat = { 0 };
bool g_initialized = false;

// 阶梯柔光体素着色器（3-band Cel Shading + 暖太阳光 + 柔冷天光补光 + 发光通水高光）
const char* kVoxelVS = R"(
#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;

uniform mat4 mvp;
uniform mat4 matModel;

out vec3 fragNormal;
out vec3 fragWorldPos;
out vec4 fragColor;

void main() {
    vec4 worldPos = matModel * vec4(vertexPosition, 1.0);
    fragWorldPos = worldPos.xyz;
    fragNormal = normalize(mat3(transpose(inverse(matModel))) * vertexNormal);
    fragColor = vertexColor;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
)";

const char* kVoxelFS = R"(
#version 330
in vec3 fragNormal;
in vec3 fragWorldPos;
in vec4 fragColor;

uniform vec4 colDiffuse;
uniform vec3 uLightDir;
uniform float uGlow;

out vec4 finalColor;

void main() {
    vec3 N = normalize(fragNormal);
    vec3 L = normalize(uLightDir);

    float ndl = dot(N, L);
    // 像素独立解谜风三阶柔和阶梯光影（兼顾立体面辨识度与温润质感）
    float band1 = smoothstep(-0.18, -0.06, ndl);
    float band2 = smoothstep( 0.25,  0.38, ndl);
    float band3 = smoothstep( 0.72,  0.84, ndl);
    float diff  = 0.56 + 0.19 * band1 + 0.17 * band2 + 0.10 * band3;

    // 暖天顶 / 微暖地面反射，避免暗面发脏
    float hemi = clamp(N.y * 0.5 + 0.5, 0.0, 1.0);
    vec3 ambientTint = mix(vec3(0.92, 0.87, 0.84), vec3(1.04, 1.02, 0.98), hemi);

    vec4 base = colDiffuse * fragColor;
    vec3 lit = base.rgb * diff * ambientTint;

    // 通水/信标自发光提亮
    lit = mix(lit, base.rgb * 1.18 + vec3(0.06, 0.08, 0.10), clamp(uGlow, 0.0, 1.0));

    finalColor = vec4(clamp(lit, 0.0, 1.0), base.a);
}
)";

void DrawLitBox(Matrix parentMat, Vector3 localPos, Vector3 size, Color col, float glow = 0.0f) {
    if (!g_initialized) VoxelRenderInit();

    Matrix S = MatrixScale(size.x, size.y, size.z);
    Matrix T = MatrixTranslate(localPos.x, localPos.y, localPos.z);
    Matrix M = MatrixMultiply(MatrixMultiply(S, T), parentMat);

    g_voxelMat.maps[MATERIAL_MAP_DIFFUSE].color = col;
    if (g_locGlow >= 0) {
        SetShaderValue(g_voxelShader, g_locGlow, &glow, SHADER_UNIFORM_FLOAT);
    }
    DrawMesh(g_cubeMesh, g_voxelMat, M);
}

Color ScaleAlpha(Color c, float factor) {
    c.a = static_cast<unsigned char>(Clamp(c.a * factor, 0.0f, 255.0f));
    return c;
}

Color Darken(Color c, float f) {
    return Color{
        static_cast<unsigned char>(c.r * f),
        static_cast<unsigned char>(c.g * f),
        static_cast<unsigned char>(c.b * f),
        c.a
    };
}

Color Lighten(Color c, float f) {
    return Color{
        static_cast<unsigned char>(c.r + (255 - c.r) * f),
        static_cast<unsigned char>(c.g + (255 - c.g) * f),
        static_cast<unsigned char>(c.b + (255 - c.b) * f),
        c.a
    };
}

// 绘制体素风格四角选中括弧（干净高级、不遮挡管道颜色）
void DrawSelectionBrackets(Vector3 worldPos, float cellSize) {
    float t = static_cast<float>(GetTime());
    float half = cellSize * (0.48f + 0.015f * std::sinf(t * 5.0f));
    float arm = cellSize * 0.17f;
    float bar = cellSize * 0.042f;
    Color col = { 56, 198, 148, 255 };

    Matrix base = MatrixTranslate(worldPos.x, worldPos.y, worldPos.z);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sy = -1; sy <= 1; sy += 2) {
            for (int sz = -1; sz <= 1; sz += 2) {
                Vector3 corner = { sx * half, sy * half, sz * half };
                DrawLitBox(base, { corner.x - sx * arm * 0.5f, corner.y, corner.z }, { arm, bar, bar }, col, 0.35f);
                DrawLitBox(base, { corner.x, corner.y - sy * arm * 0.5f, corner.z }, { bar, arm, bar }, col, 0.35f);
                DrawLitBox(base, { corner.x, corner.y, corner.z - sz * arm * 0.5f }, { bar, bar, arm }, col, 0.35f);
            }
        }
    }
}

} // namespace

void VoxelRenderInit() {
    if (g_initialized) return;
    g_voxelShader = LoadShaderFromMemory(kVoxelVS, kVoxelFS);
    g_locGlow     = GetShaderLocation(g_voxelShader, "uGlow");
    g_locLightDir = GetShaderLocation(g_voxelShader, "uLightDir");

    Vector3 lightDir = Vector3Normalize({ 0.52f, 0.88f, 0.42f });
    if (g_locLightDir >= 0) {
        SetShaderValue(g_voxelShader, g_locLightDir, &lightDir, SHADER_UNIFORM_VEC3);
    }

    g_cubeMesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    g_voxelMat = LoadMaterialDefault();
    g_voxelMat.shader = g_voxelShader;
    g_initialized = true;
}

void VoxelRenderShutdown() {
    if (!g_initialized) return;
    UnloadMesh(g_cubeMesh);
    UnloadShader(g_voxelShader);
    g_initialized = false;
}

void DrawPipeModel(
    const Pipe& pipe,
    Vector3 worldPos,
    float cellSize,
    Color color,
    bool selected,
    int sourceNetwork,
    int terminalNetwork,
    int totalSources,
    float opacityScale)
{
    if (!g_initialized) VoxelRenderInit();

    if (pipe.type == PipeType::EMPTY) {
        if (selected) DrawSelectionBrackets(worldPos, cellSize);
        return;
    }

    float t = static_cast<float>(GetTime());
    bool isFaded = (opacityScale < 0.5f);

    // 组合世界平移与平滑旋转动画残差四元数
    Quaternion q = { pipe.animQuat[0], pipe.animQuat[1], pipe.animQuat[2], pipe.animQuat[3] };
    Matrix rotMat = QuaternionToMatrix(q);
    Matrix worldMat = MatrixMultiply(rotMat, MatrixTranslate(worldPos.x, worldPos.y, worldPos.z));

    bool faces[6];
    pipe.getInterfaces(faces);

    // 基础几何尺寸（体素比例）
    float halfSize  = cellSize * 0.5f;
    float shaftW    = cellSize * 0.23f;   // 管道体素方柱粗细
    float flangeW   = cellSize * 0.31f;   // 接口法兰环宽度
    float flangeLen = cellSize * 0.085f;  // 法兰环厚度
    float hubSize   = cellSize * 0.34f;   // 中心接头体素块尺寸

    float glow = 0.0f;
    if (pipe.hasConflict) {
        glow = 0.55f + 0.25f * std::sinf(t * 9.0f);
    } else if (pipe.isConnected || sourceNetwork >= 0) {
        glow = 0.28f + 0.14f * std::sinf(t * 3.5f + worldPos.x * 0.7f + worldPos.z * 0.7f);
    }

    Color mainCol   = ScaleAlpha(color, opacityScale);
    Color flangeCol = ScaleAlpha(
        (pipe.isConnected || sourceNetwork >= 0) ? Lighten(color, 0.32f) : Color{ 218, 210, 194, 255 },
        opacityScale
    );
    Color trimCol   = ScaleAlpha(Darken(color, 0.78f), opacityScale);

    // 1. 绘制 6 个方向上已开启的体素管道段 + 阶梯法兰卡箍
    const Vector3 dirs[6] = {
        {  1,  0,  0 }, { -1,  0,  0 },
        {  0,  1,  0 }, {  0, -1,  0 },
        {  0,  0,  1 }, {  0,  0, -1 }
    };

    for (int i = 0; i < 6; ++i) {
        if (!faces[i]) continue;
        Vector3 d = dirs[i];
        float len = halfSize;
        Vector3 mid = { d.x * len * 0.5f, d.y * len * 0.5f, d.z * len * 0.5f };

        Vector3 shaftSize = {
            (std::fabs(d.x) > 0.5f) ? len : shaftW,
            (std::fabs(d.y) > 0.5f) ? len : shaftW,
            (std::fabs(d.z) > 0.5f) ? len : shaftW
        };
        DrawLitBox(worldMat, mid, shaftSize, mainCol, glow);

        if (!isFaded) {
            // 靠近接口端部的体素法兰环，一眼看清开口朝向
            Vector3 fPos = { d.x * (halfSize - flangeLen * 0.75f), d.y * (halfSize - flangeLen * 0.75f), d.z * (halfSize - flangeLen * 0.75f) };
            Vector3 fSize = {
                (std::fabs(d.x) > 0.5f) ? flangeLen : flangeW,
                (std::fabs(d.y) > 0.5f) ? flangeLen : flangeW,
                (std::fabs(d.z) > 0.5f) ? flangeLen : flangeW
            };
            DrawLitBox(worldMat, fPos, fSize, flangeCol, glow * 0.5f);
        }
    }

    // 2. 中心连接节点造型（区分普通管道、水源核心与目标终端）
    if (sourceNetwork >= 0) {
        // 水源：深色体素基座 + 悬浮缓慢旋转的多色能量水晶 + 外框像素环
        Color coreCol = ScaleAlpha(GetNetworkCoreColor(sourceNetwork), opacityScale);
        Color crownCol = ScaleAlpha(Lighten(GetNetworkFlowColor(sourceNetwork), 0.35f), opacityScale);
        DrawLitBox(worldMat, { 0, 0, 0 }, { hubSize * 1.18f, hubSize * 1.18f, hubSize * 1.18f }, coreCol, 0.35f);

        if (!isFaded) {
            // 旋转像素水晶体
            Matrix spin = MatrixMultiply(
                MatrixRotateXYZ({ t * 1.1f, t * 1.7f, 0.45f }),
                MatrixTranslate(worldPos.x, worldPos.y, worldPos.z)
            );
            float crystal = hubSize * 0.92f;
            DrawLitBox(spin, { 0, 0, 0 }, { crystal, crystal, crystal }, crownCol, 0.65f);

            // 顶部水平能量指示框
            Matrix ringSpin = MatrixMultiply(
                MatrixRotateY(-t * 1.2f),
                MatrixTranslate(worldPos.x, worldPos.y, worldPos.z)
            );
            float ringW = hubSize * 1.48f;
            float ringT = hubSize * 0.16f;
            DrawLitBox(ringSpin, { 0,  ringW * 0.5f, 0 }, { ringW, ringT, ringT }, crownCol, 0.5f);
            DrawLitBox(ringSpin, { 0, -ringW * 0.5f, 0 }, { ringW, ringT, ringT }, crownCol, 0.5f);
        }
    } else if (terminalNetwork >= 0) {
        // 终端信标：像素灯塔底座 + 对应网络颜色的核心灯块（连对同色水后点亮发光并微浮）
        bool litCorrectly = (pipe.isConnected && !pipe.hasConflict && pipe.connectedNetwork == terminalNetwork);
        Color frameCol = ScaleAlpha(Color{ 86, 82, 78, 255 }, opacityScale);
        Color lampCol = ScaleAlpha(
            litCorrectly ? GetNetworkTerminalLitColor(terminalNetwork) : GetNetworkTerminalUnlitColor(terminalNetwork),
            opacityScale
        );
        // 多源关卡时，未亮终端外圈也染上清晰对应色环，方便辨识归属水源
        if (totalSources >= 2 && !litCorrectly) {
            frameCol = ScaleAlpha(Darken(GetNetworkFlowColor(terminalNetwork), 0.72f), opacityScale);
        }

        DrawLitBox(worldMat, { 0, 0, 0 }, { hubSize * 1.22f, hubSize * 0.85f, hubSize * 1.22f }, frameCol, 0.05f);

        float lampScale = litCorrectly ? (hubSize * (0.98f + 0.08f * std::sinf(t * 5.0f))) : (hubSize * 0.86f);
        float lampGlow  = litCorrectly ? 0.72f : 0.18f;

        if (!isFaded && totalSources >= 2 && terminalNetwork == 1) {
            // 2号网络终端灯采用 45° 菱形旋转体素，形状+颜色双重区分（色弱友好！）
            Matrix dia = MatrixMultiply(MatrixRotateY(PI * 0.25f), worldMat);
            DrawLitBox(dia, { 0, 0, 0 }, { lampScale, lampScale * 1.15f, lampScale }, lampCol, lampGlow);
        } else if (!isFaded && totalSources >= 2 && terminalNetwork == 2) {
            // 3号网络终端灯采用双轴旋转八面体风格体素
            Matrix oct = MatrixMultiply(MatrixRotateXYZ({ PI * 0.25f, t * 0.9f, PI * 0.25f }), MatrixTranslate(worldPos.x, worldPos.y, worldPos.z));
            DrawLitBox(oct, { 0, 0, 0 }, { lampScale * 0.95f, lampScale * 0.95f, lampScale * 0.95f }, lampCol, lampGlow);
        } else {
            DrawLitBox(worldMat, { 0, 0, 0 }, { lampScale, lampScale * 1.18f, lampScale }, lampCol, lampGlow);
        }
    } else {
        // 普通管道接头：双层切角体素枢纽
        DrawLitBox(worldMat, { 0, 0, 0 }, { hubSize, hubSize, hubSize }, mainCol, glow);
        if (!isFaded) {
            DrawLitBox(worldMat, { 0, 0, 0 }, { hubSize * 1.08f, hubSize * 0.45f, hubSize * 1.08f }, trimCol, glow * 0.4f);
        }
    }

    // 3. 选中态：精致四角像素括弧
    if (selected && !isFaded) {
        DrawSelectionBrackets(worldPos, cellSize);
    }
}

void DrawHintGhostModel(uint8_t targetMask, Vector3 worldPos, float cellSize) {
    if (!g_initialized) VoxelRenderInit();
    if (targetMask == 0) return;

    float t = static_cast<float>(GetTime());
    float pulse = 0.48f + 0.22f * std::sinf(t * 6.0f);
    unsigned char alpha = static_cast<unsigned char>(pulse * 220.0f);

    Color ghostCol = { 255, 224, 72, alpha };
    Color wireCol  = { 255, 196, 36, 235 };

    Matrix worldMat = MatrixTranslate(worldPos.x, worldPos.y, worldPos.z);
    float halfSize = cellSize * 0.5f;
    float shaftW   = cellSize * 0.29f;
    float hubSize  = cellSize * 0.40f;

    const Vector3 dirs[6] = {
        {  1,  0,  0 }, { -1,  0,  0 },
        {  0,  1,  0 }, {  0, -1,  0 },
        {  0,  0,  1 }, {  0,  0, -1 }
    };

    DrawLitBox(worldMat, { 0, 0, 0 }, { hubSize, hubSize, hubSize }, ghostCol, 0.75f);
    for (int i = 0; i < 6; ++i) {
        if (((targetMask >> i) & 1) == 0) continue;
        Vector3 d = dirs[i];
        Vector3 mid = { d.x * halfSize * 0.5f, d.y * halfSize * 0.5f, d.z * halfSize * 0.5f };
        Vector3 sz = {
            (std::fabs(d.x) > 0.5f) ? halfSize : shaftW,
            (std::fabs(d.y) > 0.5f) ? halfSize : shaftW,
            (std::fabs(d.z) > 0.5f) ? halfSize : shaftW
        };
        DrawLitBox(worldMat, mid, sz, ghostCol, 0.75f);
    }

    // 外部警示金框
    float boxSz = cellSize * (0.94f + 0.04f * std::sinf(t * 6.0f));
    DrawCubeWires(worldPos, boxSz, boxSz, boxSz, wireCol);
}
