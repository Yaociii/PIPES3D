#include "select.h"
#include "ui.h"
#include "i18n.h"
#include "font_manager.h"
#include "tutorial.h"
#include "../core/pipe.h"
#include "../core/bfs_solver.h"
#include "../level/level_manager.h"
#include "../audio/audio_manager.h"
#include "../render/board_visual.h"
#include "../render/renderer.h"
#include "rlgl.h"
#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>

namespace {

struct LevelThumb {
    bool metaLoaded = false;
    bool texReady   = false;
    int width  = 3;
    int height = 3;
    int depth  = 1;
    int sourceCount = 1;
    RenderTexture2D rt = { 0 };
};

// 每张上锁卡片的独立撬锁动效状态
struct LockAnimState {
    int   hits               = 0;     // 当前连击次数 0..4（第 5 下崩解！）
    float shakeTimer         = 0.0f;  // 晃动剩余时长
    float shakeDuration      = 0.35f; // 本次晃动总时长
    float shakeAmp           = 0.0f;  // 晃动幅度（像素）
    float hitFlash           = 0.0f;  // 受击白金高光闪白
    float idleResetTimer     = 0.0f;  // 停点 2.5s 后恢复平静
    float unlockBurstTimer   = 0.0f;  // 崩解后的金色扩散环与遮罩消散动画
    float unlockedToastTimer = 0.0f;  // 崩解后浮起的「已撬开！」提示时长
};

// 撬锁火花与锁体崩解的像素碎片粒子（随滚动区域一起绘制）
struct LockParticle {
    float x, y;         // 相对滚动内容坐标（不随滚轮错位）
    float vx, vy;
    float size;
    float angle;
    float spin;
    float life;
    float maxLife;
    float gravity;
    Color color;
    bool  outlined;
};

LevelThumb    g_thumbs[GAME_TOTAL_LEVELS];
LockAnimState g_locks[GAME_TOTAL_LEVELS];
std::vector<LockParticle> g_particles;
std::mt19937 g_fxRng(20261213u);
float g_scrollY = 0.0f;

constexpr int   THUMB_W = 220;
constexpr int   THUMB_H = 140;
constexpr int   LOCK_BREAK_HITS = 5;
constexpr float LOCK_IDLE_RESET = 2.5f;

float RandRange(float lo, float hi) {
    std::uniform_real_distribution<float> dist(lo, hi);
    return dist(g_fxRng);
}

void SpawnLockHitSparks(float contentX, float contentY, int hits) {
    int count = (hits <= 2) ? 6 : (hits == 3 ? 11 : 16);
    for (int i = 0; i < count; ++i) {
        float ang = RandRange(-PI, PI);
        float spd = RandRange(55.0f, 120.0f + hits * 32.0f);
        LockParticle p;
        p.x = contentX + RandRange(-14.0f, 14.0f);
        p.y = contentY + RandRange(-12.0f, 12.0f);
        p.vx = std::cosf(ang) * spd;
        p.vy = std::sinf(ang) * spd - RandRange(25.0f, 80.0f);
        p.size = RandRange(3.0f, (hits >= 3) ? 6.0f : 4.5f);
        p.angle = RandRange(0.0f, 360.0f);
        p.spin  = RandRange(-420.0f, 420.0f);
        p.maxLife = RandRange(0.28f, 0.55f);
        p.life = p.maxLife;
        p.gravity = 420.0f;
        p.outlined = (hits >= 3 && (i % 3 == 0));

        if (hits <= 2) {
            // 轻晃掉灰与铁屑
            p.color = (i % 2 == 0) ? Color{ 196, 190, 178, 255 } : Color{ 148, 156, 166, 255 };
        } else {
            // 裂纹火花：金橙与亮白交织
            int k = i % 3;
            p.color = (k == 0) ? Color{ 255, 226, 92, 255 }
                    : (k == 1) ? PX_AMBER
                    : Color{ 255, 250, 232, 255 };
        }
        g_particles.push_back(p);
    }
}

void SpawnLockShatterExplosion(float contentX, float contentY) {
    // 1. 锁体黄铜大块碎片（12 块）
    for (int i = 0; i < 12; ++i) {
        float ang = RandRange(-PI, PI);
        float spd = RandRange(90.0f, 250.0f);
        LockParticle p;
        p.x = contentX + RandRange(-16.0f, 16.0f);
        p.y = contentY + RandRange(-6.0f, 14.0f);
        p.vx = std::cosf(ang) * spd;
        p.vy = std::sinf(ang) * spd - RandRange(90.0f, 190.0f);
        p.size = RandRange(7.0f, 12.0f);
        p.angle = RandRange(0.0f, 360.0f);
        p.spin  = RandRange(-620.0f, 620.0f);
        p.maxLife = RandRange(0.65f, 1.05f);
        p.life = p.maxLife;
        p.gravity = 580.0f;
        p.color = (i % 2 == 0) ? Color{ 232, 174, 58, 255 } : Color{ 196, 134, 38, 255 };
        p.outlined = true;
        g_particles.push_back(p);
    }

    // 2. 锁梁精钢碎片（8 块，偏上方飞溅）
    for (int i = 0; i < 8; ++i) {
        float ang = RandRange(-PI * 0.9f, -PI * 0.1f);
        float spd = RandRange(110.0f, 260.0f);
        LockParticle p;
        p.x = contentX + RandRange(-12.0f, 12.0f);
        p.y = contentY - RandRange(8.0f, 20.0f);
        p.vx = std::cosf(ang) * spd;
        p.vy = std::sinf(ang) * spd - RandRange(50.0f, 120.0f);
        p.size = RandRange(6.0f, 10.0f);
        p.angle = RandRange(0.0f, 360.0f);
        p.spin  = RandRange(-700.0f, 700.0f);
        p.maxLife = RandRange(0.60f, 0.95f);
        p.life = p.maxLife;
        p.gravity = 560.0f;
        p.color = (i % 2 == 0) ? Color{ 208, 218, 228, 255 } : Color{ 142, 154, 168, 255 };
        p.outlined = true;
        g_particles.push_back(p);
    }

    // 3. 金色星芒火花（12 粒，轻盈飘散）
    for (int i = 0; i < 12; ++i) {
        float ang = (2.0f * PI * i) / 12.0f + RandRange(-0.18f, 0.18f);
        float spd = RandRange(120.0f, 220.0f);
        LockParticle p;
        p.x = contentX;
        p.y = contentY;
        p.vx = std::cosf(ang) * spd;
        p.vy = std::sinf(ang) * spd - 30.0f;
        p.size = RandRange(4.0f, 7.0f);
        p.angle = 45.0f;
        p.spin  = RandRange(-300.0f, 300.0f);
        p.maxLife = RandRange(0.45f, 0.78f);
        p.life = p.maxLife;
        p.gravity = 210.0f;
        p.color = (i % 2 == 0) ? Color{ 255, 240, 128, 255 } : WHITE;
        p.outlined = false;
        g_particles.push_back(p);
    }
}

void UpdateLockAnimations(float dt) {
    for (int i = 0; i < GAME_TOTAL_LEVELS; ++i) {
        LockAnimState& st = g_locks[i];
        if (st.shakeTimer > 0.0f) {
            st.shakeTimer = std::max(0.0f, st.shakeTimer - dt);
        }
        if (st.hitFlash > 0.0f) {
            st.hitFlash = std::max(0.0f, st.hitFlash - dt * 4.5f);
        }
        if (st.hits > 0 && st.idleResetTimer > 0.0f) {
            st.idleResetTimer -= dt;
            if (st.idleResetTimer <= 0.0f) {
                st.hits = 0;
                st.shakeAmp = 0.0f;
            }
        }
        if (st.unlockBurstTimer > 0.0f) {
            st.unlockBurstTimer = std::max(0.0f, st.unlockBurstTimer - dt);
        }
        if (st.unlockedToastTimer > 0.0f) {
            st.unlockedToastTimer = std::max(0.0f, st.unlockedToastTimer - dt);
        }
    }

    for (auto it = g_particles.begin(); it != g_particles.end(); ) {
        it->life -= dt;
        if (it->life <= 0.0f) {
            it = g_particles.erase(it);
        } else {
            it->vy += it->gravity * dt;
            it->x  += it->vx * dt;
            it->y  += it->vy * dt;
            it->angle += it->spin * dt;
            ++it;
        }
    }
}

// 绘制精致像素挂锁（支持旋转晃动、渐进裂纹、受击闪白与第 4 击发烫微颤）
void DrawPixelPadlock(float cx, float cy, const LockAnimState& st, bool hovered) {
    float now = (float)GetTime();
    float offX = 0.0f, offY = 0.0f, tiltDeg = 0.0f;

    if (st.shakeTimer > 0.0f) {
        float ratio = st.shakeTimer / std::max(0.01f, st.shakeDuration);
        float freq = 36.0f + st.hits * 11.0f;
        float wave = std::sinf(now * freq);
        offX = wave * st.shakeAmp * ratio;
        offY = std::cosf(now * freq * 1.3f) * st.shakeAmp * 0.35f * ratio;
        tiltDeg = wave * (7.0f + st.hits * 4.0f) * ratio;
    } else if (st.hits >= 3) {
        // 3~4 次连击后即使停顿瞬间也保留焦躁微颤，暗示马上就要炸裂！
        float amp = (st.hits == 4) ? 2.4f : 1.0f;
        offX = std::sinf(now * 48.0f) * amp;
        tiltDeg = std::cosf(now * 44.0f) * (st.hits == 4 ? 4.5f : 2.0f);
    }

    float scale = hovered ? 1.06f : 1.0f;
    if (st.hitFlash > 0.0f) {
        scale += st.hitFlash * 0.14f;
    }

    // 锁梁被震松上弹偏移
    int shackleLift = (st.hits >= 4) ? 5 : (st.hits == 3 ? 2 : 0);

    rlPushMatrix();
    rlTranslatef(cx + offX, cy + offY, 0.0f);
    rlRotatef(tiltDeg, 0.0f, 0.0f, 1.0f);
    rlScalef(scale, scale, 1.0f);

    // 1. 底部柔和像素投影
    DrawRectangle(-17, 16, 38, 6, Color{ 38, 32, 28, 125 });

    // 2. U 型像素精钢锁梁
    Color steelMain = (st.hitFlash > 0.3f) ? WHITE : Color{ 204, 214, 224, 255 };
    Color steelDark = Color{ 138, 150, 164, 255 };
    int sy = -25 - shackleLift;

    // 锁梁外轮廓
    DrawRectangle(-13, sy,      26, 8,  PX_BORDER);
    DrawRectangle(-15, sy + 4,  8,  18, PX_BORDER);
    DrawRectangle(  7, sy + 4,  8,  18, PX_BORDER);
    // 锁梁内部填充 + 高光
    DrawRectangle(-10, sy + 2,  20, 4,  steelMain);
    DrawRectangle(-13, sy + 5,  4,  15, steelMain);
    DrawRectangle(  9, sy + 5,  4,  15, steelDark);
    DrawRectangle(-12, sy + 4,  3,  5,  WHITE);

    // 3. 黄铜/古铜像素锁体
    Color bodyBase  = Color{ 230, 174, 60, 255 };
    Color bodyLight = Color{ 252, 214, 114, 255 };
    Color bodyShade = Color{ 184, 124, 34, 255 };
    if (st.hits == 4) {
        // 第 4 击发烫偏红橙警示
        bodyBase = Color{ 242, 146, 52, 255 };
    }
    if (st.hitFlash > 0.05f) {
        float f = std::min(1.0f, st.hitFlash);
        bodyBase = Color{
            (unsigned char)(bodyBase.r + (255 - bodyBase.r) * f),
            (unsigned char)(bodyBase.g + (255 - bodyBase.g) * f),
            (unsigned char)(bodyBase.b + (255 - bodyBase.b) * f),
            255
        };
    }

    // 锁体切角外框
    DrawRectangle(-18, -6, 36, 26, PX_BORDER);
    DrawRectangle(-20, -4, 40, 22, PX_BORDER);
    // 锁体主面 + 斜面高光/暗面
    DrawRectangle(-17, -3, 34, 20, bodyBase);
    DrawRectangle(-17, -3, 34, 4,  bodyLight);
    DrawRectangle(-17, -3, 4,  20, bodyLight);
    DrawRectangle(-17, 13, 34, 4,  bodyShade);
    DrawRectangle( 13, -3, 4,  20, bodyShade);

    // 4. 锁孔
    DrawRectangle(-4, 1, 8, 6, PX_BORDER);
    DrawRectangle(-3, 6, 6, 6, PX_BORDER);
    DrawRectangle(-1, 2, 2, 2, Color{ 120, 108, 92, 255 });

    // 5. 渐进像素裂纹（第 3 击起出现裂痕，第 4 击裂纹加深并透出金光！）
    if (st.hits >= 3) {
        Color crackCol = Color{ 54, 40, 32, 255 };
        // 主裂纹（从右上劈向左下）
        DrawRectangle(  8, -4, 3, 5, crackCol);
        DrawRectangle(  5,  0, 4, 3, crackCol);
        DrawRectangle(  2,  2, 4, 4, crackCol);
        DrawRectangle( -2,  6, 4, 3, crackCol);
        DrawRectangle( -6,  9, 4, 4, crackCol);
        DrawRectangle( -9, 13, 3, 4, crackCol);

        if (st.hits >= 4) {
            // 支裂纹 + 内部迸发的亮金光线
            DrawRectangle(-13, -3, 3, 4, crackCol);
            DrawRectangle(-10,  0, 4, 3, crackCol);
            DrawRectangle( -7,  2, 3, 4, crackCol);
            DrawRectangle(  4,  7, 4, 3, crackCol);
            DrawRectangle(  8, 10, 4, 4, crackCol);

            // 裂缝核心透出脉冲亮金光
            float glow = 0.55f + 0.45f * std::sinf(now * 24.0f);
            Color seamGlow = { 255, 240, 120, static_cast<unsigned char>(glow * 240.0f) };
            DrawRectangle(  6, -1, 2, 3, seamGlow);
            DrawRectangle(  2,  3, 3, 2, seamGlow);
            DrawRectangle( -4,  7, 3, 2, seamGlow);
            DrawRectangle( -8,  1, 2, 2, seamGlow);
        }
    }

    rlPopMatrix();
}

void GenerateThumbForLevel(int idx) {
    if (idx < 0 || idx >= ENDLESS_LEVEL_INDEX) return;
    LevelThumb& th = g_thumbs[idx];
    if (th.texReady) return;

    LevelData lv = LoadLevelByIndex(idx);
    if (lv.cells.empty()) {
        th.metaLoaded = true;
        return;
    }
    th.width = lv.width;
    th.height = lv.height;
    th.depth = lv.depth;
    th.sourceCount = lv.sourceCount;
    th.metaLoaded = true;

    SolveBFS(lv, nullptr);

    if (th.rt.id == 0) {
        th.rt = LoadRenderTexture(THUMB_W, THUMB_H);
        SetTextureFilter(th.rt.texture, TEXTURE_FILTER_POINT);
    }

    float spanX = lv.width  * CELL_SIZE;
    float spanY = lv.depth  * CELL_SIZE;
    float spanZ = lv.height * CELL_SIZE;
    float radius = 0.5f * std::sqrt(spanX * spanX + spanY * spanY + spanZ * spanZ);
    float dist = std::max(7.0f, radius * 2.35f);

    Camera3D cam = { 0 };
    cam.target   = { 0.0f, spanY * 0.5f, 0.0f };
    cam.position = {
        dist * std::cosf(34.0f * DEG2RAD) * std::sinf(42.0f * DEG2RAD),
        cam.target.y + dist * std::sinf(34.0f * DEG2RAD),
        dist * std::cosf(34.0f * DEG2RAD) * std::cosf(42.0f * DEG2RAD)
    };
    cam.up = { 0, 1, 0 };
    cam.fovy = 44.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    BeginTextureMode(th.rt);
    ClearBackground(Color{ 246, 238, 222, 255 });
    BeginMode3D(cam);
    RenderBoardPreview(lv);
    EndMode3D();
    EndTextureMode();

    th.texReady = true;
}

struct ChapterDef {
    TextId title;
    int startIdx;
    int endIdx;
    Color color;
};

const ChapterDef kChapters[6] = {
    { TextId::CHAPTER_TUTORIAL, 0,  3,  PX_BLUE   },
    { TextId::CHAPTER_STEREO,   4,  10, PX_GREEN  },
    { TextId::CHAPTER_GIANT,    11, 17, PX_GOLD   },
    { TextId::CHAPTER_DUAL,     18, 24, PX_AMBER  },
    { TextId::CHAPTER_TRIPLE,   25, 28, PX_VIOLET },
    { TextId::CHAPTER_ENDLESS,  29, 29, PX_RED    }
};

} // namespace

void SelectShutdown() {
    for (int i = 0; i < GAME_TOTAL_LEVELS; ++i) {
        if (g_thumbs[i].rt.id != 0) {
            UnloadRenderTexture(g_thumbs[i].rt);
            g_thumbs[i].rt = { 0 };
        }
        g_thumbs[i].texReady = false;
        g_thumbs[i].metaLoaded = false;
    }
    g_particles.clear();
}

int UIDrawLevelSelect(PlayerProgress& progress, bool& backClicked)
{
    backClicked = false;
    float dt = GetFrameTime();
    UpdateLockAnimations(dt);

    // 每帧渐进生成最多 3 张 3D 实时缩略图
    int generatedThisFrame = 0;
    for (int i = 0; i < ENDLESS_LEVEL_INDEX && generatedThisFrame < 3; ++i) {
        if (!g_thumbs[i].texReady) {
            GenerateThumbForLevel(i);
            generatedThisFrame++;
        }
    }

    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    DrawCozyBackdrop();

    // 顶部栏
    Rectangle retBtn = { 24.0f, 18.0f, 126.0f, 44.0f };
    if (DrawPixelButton(retBtn, Tr(TextId::BTN_RETURN), PX_BODY, false, PX_AMBER) || IsKeyPressed(KEY_ESCAPE)) {
        backClicked = true;
        return -1;
    }

    DrawPixelTextCentered(Tr(TextId::SELECT_TITLE), sw * 0.5f, 22.0f, PX_H1, PX_TEXT);

    // 真实通关进度计数徽章（跳过不算通关！）
    char progBuf[32];
    std::snprintf(progBuf, sizeof(progBuf), "%d / %d", progress.clearedCount(), ENDLESS_LEVEL_INDEX);
    DrawPixelBadge({ sw - 122.0f, 22.0f, 98.0f, 34.0f }, progBuf, 16.0f, PX_CARD, PX_TEXT);

    // 可视滚动区域
    float viewX = 24.0f;
    float viewY = 78.0f;
    float scrollBarW = 16.0f;
    float viewW = sw - viewX * 2.0f - scrollBarW - 10.0f;
    float viewH = sh - viewY - 18.0f;

    int cols = (sw >= 1150.0f) ? 4 : 3;
    float gapX = 18.0f;
    float gapY = 18.0f;
    float cardW = (viewW - gapX * (cols - 1)) / cols;
    float cardH = std::max(182.0f, cardW * 0.72f);
    float chapHdrH = 40.0f;

    float totalH = 12.0f;
    for (int ch = 0; ch < 6; ++ch) {
        int count = kChapters[ch].endIdx - kChapters[ch].startIdx + 1;
        int rows = (count + cols - 1) / cols;
        totalH += chapHdrH + 10.0f + rows * (cardH + gapY) + 12.0f;
    }

    float wheel = GetMouseWheelMove();
    g_scrollY -= wheel * 56.0f;
    float maxScroll = std::max(0.0f, totalH - viewH);
    g_scrollY = std::max(0.0f, std::min(maxScroll, g_scrollY));

    int selectedLevel = -1;

    BeginScissorMode((int)viewX, (int)viewY, (int)viewW + 4, (int)viewH);

    float curY = viewY + 8.0f - g_scrollY;
    for (int ch = 0; ch < 6; ++ch) {
        const ChapterDef& cd = kChapters[ch];

        if (curY + chapHdrH >= viewY - 20.0f && curY <= viewY + viewH + 20.0f) {
            Rectangle hdrR = { viewX + 2.0f, curY, viewW - 4.0f, chapHdrH };
            DrawRectangleRec(hdrR, PX_CARD_ALT);
            DrawRectangle((int)hdrR.x, (int)hdrR.y, 10, (int)hdrR.height, cd.color);
            DrawRectangleLinesEx(hdrR, 2.0f, PX_BORDER);
            DrawPixelText(Tr(cd.title), hdrR.x + 22.0f, hdrR.y + 10.0f, PX_BODY, PX_TEXT);
        }
        curY += chapHdrH + 10.0f;

        int count = cd.endIdx - cd.startIdx + 1;
        int rows = (count + cols - 1) / cols;

        for (int i = cd.startIdx; i <= cd.endIdx; ++i) {
            int local = i - cd.startIdx;
            int r = local / cols;
            int c = local % cols;
            float cx = viewX + 2.0f + c * (cardW + gapX);
            float cy = curY + r * (cardH + gapY);

            if (cy + cardH < viewY - 20.0f || cy > viewY + viewH + 20.0f) continue;

            Rectangle card = { cx, cy, cardW - 4.0f, cardH };
            bool isEndless = (i == ENDLESS_LEVEL_INDEX);
            bool locked    = (!isEndless && !progress.isUnlocked(i));
            bool isCleared = (!isEndless && progress.isCleared(i));
            bool inView    = CheckCollisionPointRec(mouse, { viewX, viewY, viewW, viewH });
            bool hovered   = inView && CheckCollisionPointRec(mouse, card);

            LockAnimState& lockSt = g_locks[i];

            // 连击 3~4 下时，整张卡片也微微跟着共振！
            Rectangle drawCard = card;
            if (locked && lockSt.shakeTimer > 0.0f && lockSt.hits >= 3) {
                float ratio = lockSt.shakeTimer / std::max(0.01f, lockSt.shakeDuration);
                float cardShake = std::sinf((float)GetTime() * 52.0f) * (lockSt.hits == 4 ? 3.0f : 1.5f) * ratio;
                drawCard.x += cardShake;
            }

            Color borderCol = PX_BORDER;
            if (!locked && hovered) borderCol = cd.color;
            else if (locked && lockSt.hits >= 3) borderCol = PX_AMBER;
            else if (lockSt.unlockBurstTimer > 0.0f) borderCol = PX_GOLD;

            Color cardFill = (!locked && hovered) ? PX_BTN_HOVER : PX_CARD;
            DrawPixelPanel(drawCard, cardFill, borderCol, 3, (!locked && hovered) ? 5 : 4);

            // 预览图区域
            Rectangle imgR = { drawCard.x + 8.0f, drawCard.y + 8.0f, drawCard.width - 16.0f, drawCard.height - 56.0f };
            DrawRectangleRec(imgR, Color{ 244, 236, 220, 255 });

            if (isEndless) {
                DrawRectangleGradientV((int)imgR.x, (int)imgR.y, (int)imgR.width, (int)imgR.height,
                                       Color{ 248, 238, 224, 255 }, Color{ 232, 220, 244, 255 });
                float midX = imgR.x + imgR.width * 0.5f;
                float midY = imgR.y + imgR.height * 0.45f;
                DrawPixelDroplet(midX - 28.0f, midY, 4.0f, PX_BLUE);
                DrawPixelDroplet(midX,         midY - 6.0f, 4.5f, PX_AMBER);
                DrawPixelDroplet(midX + 28.0f, midY, 4.0f, PX_VIOLET);
                DrawPixelTextCentered("1 ~ 3 SRC", midX, imgR.y + imgR.height - 26.0f, 14.0f, PX_TEXT_MUTED);
            } else if (g_thumbs[i].texReady) {
                const Texture2D& tex = g_thumbs[i].rt.texture;
                DrawTexturePro(
                    tex,
                    { 0.0f, 0.0f, (float)tex.width, -(float)tex.height },
                    imgR,
                    { 0.0f, 0.0f },
                    0.0f,
                    locked ? Color{ 170, 164, 156, 185 } : WHITE
                );
            }
            DrawRectangleLinesEx(imgR, 2.0f, PX_BEVEL_DARK);

            float lockCenterX = imgR.x + imgR.width * 0.5f;
            float lockCenterY = imgR.y + imgR.height * 0.46f;

            // 上锁遮罩 + 可连续敲击晃动/裂纹/崩解的像素挂锁
            if (locked) {
                // 随连击进度微微减弱压暗，带来“即将破开”的透气感
                unsigned char veilAlpha = static_cast<unsigned char>(std::max(55, 118 - lockSt.hits * 12));
                DrawRectangleRec(imgR, Color{ 56, 48, 42, veilAlpha });

                DrawPixelPadlock(lockCenterX, lockCenterY, lockSt, hovered);

                // 初次点击后在锁下方显示俏皮递进提示
                if (lockSt.hits >= 1 && lockSt.hits <= 4) {
                    const TextId hintIds[4] = {
                        TextId::LOCK_HINT_1,
                        TextId::LOCK_HINT_2,
                        TextId::LOCK_HINT_3,
                        TextId::LOCK_HINT_4
                    };
                    Color tipBg = (lockSt.hits >= 3) ? PX_AMBER : PX_CARD;
                    Color tipFg = (lockSt.hits >= 3) ? WHITE : PX_TEXT;
                    const char* tipStr = Tr(hintIds[lockSt.hits - 1]);
                    Vector2 tSz = MeasurePixelText(tipStr, 12.0f);
                    float bw = std::min(imgR.width - 12.0f, tSz.x + 16.0f);
                    DrawPixelBadge(
                        { lockCenterX - bw * 0.5f, imgR.y + imgR.height - 26.0f, bw, 22.0f },
                        tipStr, 12.0f, tipBg, tipFg
                    );
                }

                // 监听上锁卡片的连续点击：第 1~4 次晃动+裂纹+火花，第 5 次崩解解锁！
                if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    lockSt.hits++;
                    lockSt.idleResetTimer = LOCK_IDLE_RESET;
                    lockSt.hitFlash = 1.0f;

                    float contentCenterX = lockCenterX;
                    float contentCenterY = lockCenterY + g_scrollY;

                    if (lockSt.hits >= LOCK_BREAK_HITS) {
                        // 第 5 击：锁体崩解，解锁当前关卡并保存！
                        lockSt.hits = 0;
                        lockSt.shakeTimer = 0.0f;
                        lockSt.unlockBurstTimer = 0.50f;
                        lockSt.unlockedToastTimer = 1.15f;
                        progress.unlock(i);
                        SavePlayerProgress(progress);
                        SpawnLockShatterExplosion(contentCenterX, contentCenterY);
                        AudioPlaySFX_LockBreak();
                    } else {
                        // 第 1~4 击：递进晃动幅度 + 音高升高 + 飞溅尘埃/火花
                        lockSt.shakeDuration = 0.28f + lockSt.hits * 0.05f;
                        lockSt.shakeTimer    = lockSt.shakeDuration;
                        lockSt.shakeAmp      = 2.6f + lockSt.hits * 2.2f;
                        SpawnLockHitSparks(contentCenterX, contentCenterY, lockSt.hits);
                        AudioPlaySFX_LockHit(lockSt.hits);
                    }
                }
            } else {
                // 刚撬开时的金色闪光消散与像素冲击波框
                if (lockSt.unlockBurstTimer > 0.0f) {
                    float p = 1.0f - (lockSt.unlockBurstTimer / 0.50f); // 0 -> 1
                    unsigned char flashA = static_cast<unsigned char>((1.0f - p) * 190.0f);
                    DrawRectangleRec(imgR, Color{ 255, 240, 150, flashA });

                    float ringHalfW = 18.0f + p * (imgR.width * 0.52f);
                    float ringHalfH = 14.0f + p * (imgR.height * 0.52f);
                    Color ringCol = { 255, 212, 64, static_cast<unsigned char>((1.0f - p) * 255.0f) };
                    DrawRectangleLinesEx(
                        { lockCenterX - ringHalfW, lockCenterY - ringHalfH, ringHalfW * 2.0f, ringHalfH * 2.0f },
                        3.0f, ringCol
                    );
                }

                // 刚撬开后飘起的「已撬开！」小徽章
                if (lockSt.unlockedToastTimer > 0.0f) {
                    float p = 1.0f - (lockSt.unlockedToastTimer / 1.15f);
                    float floatY = lockCenterY - 12.0f - p * 26.0f;
                    float alpha = (p < 0.7f) ? 1.0f : (1.0f - (p - 0.7f) / 0.3f);
                    const char* okTxt = Tr(TextId::LOCK_UNLOCKED);
                    Vector2 tSz = MeasurePixelText(okTxt, 14.0f);
                    float bw = tSz.x + 20.0f;
                    Rectangle badgeR = { lockCenterX - bw * 0.5f, floatY, bw, 24.0f };
                    DrawRectangleRec(badgeR, Fade(PX_GREEN, alpha));
                    DrawRectangleLinesEx(badgeR, 2.0f, Fade(PX_BORDER, alpha));
                    DrawPixelTextCentered(okTxt, lockCenterX, floatY + 5.0f, 14.0f, Fade(WHITE, alpha));
                }

                // 已解锁卡片：单击直接进入该关卡（避免与刚破锁那同一帧误触发）
                if (hovered && lockSt.unlockBurstTimer <= 0.35f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    selectedLevel = i;
                }
            }

            // 右上角机制徽章（教学 / 双源 / 三源 / 超大 / 无尽）
            const char* tagText = nullptr;
            Color tagBg = PX_BLUE;
            if (isEndless) {
                tagText = Tr(TextId::TAG_ENDLESS); tagBg = PX_RED;
            } else if (IsTutorialLevel(i)) {
                tagText = Tr(TextId::TAG_TUTORIAL); tagBg = PX_GREEN;
            } else if (g_thumbs[i].sourceCount >= 3) {
                tagText = Tr(TextId::TAG_TRIPLE); tagBg = PX_VIOLET;
            } else if (g_thumbs[i].sourceCount == 2) {
                tagText = Tr(TextId::TAG_DUAL); tagBg = PX_AMBER;
            } else if (g_thumbs[i].width >= 7 || g_thumbs[i].depth >= 4) {
                tagText = Tr(TextId::TAG_GIANT); tagBg = PX_GOLD;
            }
            if (tagText) {
                Color tagFg = (tagBg.r == PX_GOLD.r && tagBg.g == PX_GOLD.g) ? PX_TEXT : WHITE;
                DrawPixelBadge({ imgR.x + imgR.width - 58.0f, imgR.y + 6.0f, 52.0f, 22.0f }, tagText, 12.0f, tagBg, tagFg);
            }

            // 左上角已通关绿色像素对勾印章（只有真实通关才显示，跳关解锁不给假对勾）
            if (isCleared) {
                Rectangle ck = { imgR.x + 6.0f, imgR.y + 6.0f, 22.0f, 22.0f };
                DrawRectangleRec(ck, PX_GREEN);
                DrawRectangleLinesEx(ck, 2.0f, PX_BORDER);
                DrawPixelCheck(ck.x + 2.0f, ck.y + 2.0f, 18.0f, WHITE);
            }

            // 底部信息条
            float footY = imgR.y + imgR.height + 8.0f;
            char lvName[32];
            if (isEndless) {
                std::snprintf(lvName, sizeof(lvName), "%s", Tr(TextId::LEVEL_ENDLESS));
            } else {
                std::snprintf(lvName, sizeof(lvName), Tr(TextId::LEVEL_FMT), i + 1);
            }
            DrawPixelText(lvName, drawCard.x + 10.0f, footY, 16.0f, locked ? PX_TEXT_MUTED : PX_TEXT);

            if (!isEndless && g_thumbs[i].metaLoaded) {
                char dimBuf[24];
                std::snprintf(dimBuf, sizeof(dimBuf), "%dx%dx%d", g_thumbs[i].width, g_thumbs[i].height, g_thumbs[i].depth);
                DrawPixelText(dimBuf, drawCard.x + 10.0f, footY + 20.0f, 13.0f, PX_TEXT_MUTED);

                Color sCols[3] = { PX_BLUE, PX_AMBER, PX_VIOLET };
                int sc = std::min(3, std::max(1, g_thumbs[i].sourceCount));
                for (int s = 0; s < sc; ++s) {
                    float dx = drawCard.x + drawCard.width - 16.0f - (sc - 1 - s) * 14.0f;
                    DrawPixelDroplet(dx, footY + 18.0f, 2.2f, sCols[s]);
                }
            }
        }

        curY += rows * (cardH + gapY) + 12.0f;
    }

    // 在卡片上方渲染所有飞溅的像素碎片与火花（支持旋转与渐隐）
    for (const auto& p : g_particles) {
        float alpha = std::min(1.0f, p.life / std::max(0.01f, p.maxLife * 0.45f));
        float screenY = p.y - g_scrollY;
        if (screenY < viewY - 30.0f || screenY > viewY + viewH + 30.0f) continue;

        rlPushMatrix();
        rlTranslatef(p.x, screenY, 0.0f);
        rlRotatef(p.angle, 0.0f, 0.0f, 1.0f);
        float half = p.size * 0.5f;
        if (p.outlined) {
            DrawRectangle((int)(-half - 1.5f), (int)(-half - 1.5f), (int)(p.size + 3.0f), (int)(p.size + 3.0f), Fade(PX_BORDER, alpha));
        }
        DrawRectangle((int)(-half), (int)(-half), (int)p.size, (int)p.size, Fade(p.color, alpha));
        rlPopMatrix();
    }

    EndScissorMode();

    // 右侧像素滚动条
    Rectangle track = { sw - 22.0f - scrollBarW, viewY, scrollBarW, viewH };
    DrawRectangleRec(track, PX_CARD_ALT);
    DrawRectangleLinesEx(track, 2.0f, PX_BORDER);

    float ratio = std::min(1.0f, viewH / std::max(1.0f, totalH));
    float thumbH = std::max(36.0f, viewH * ratio);
    float thumbY = viewY + (maxScroll > 0.0f ? (g_scrollY / maxScroll) * (viewH - thumbH) : 0.0f);
    Rectangle thumb = { track.x + 2.0f, thumbY + 2.0f, track.width - 4.0f, thumbH - 4.0f };
    DrawRectangleRec(thumb, PX_AMBER);
    DrawRectangleLinesEx(thumb, 2.0f, PX_BORDER);

    return selectedLevel;
}
