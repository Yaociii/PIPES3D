#include "settings.h"
#include "ui.h"
#include "i18n.h"
#include "font_manager.h"
#include "../audio/audio_manager.h"
#include "../render/board_visual.h"
#include "raylib.h"
#include <cstdio>
#include <fstream>
#include <algorithm>

struct PixelSlider {
    Rectangle track;
    float value;
    bool dragging;
};

static void DrawPixelSlider(const PixelSlider& sld, const char* label, float labelX, float labelY, float fontSize, Color fillCol) {
    DrawPixelText(label, labelX, labelY, fontSize, PX_TEXT);

    // 像素凹槽轨道
    DrawRectangle((int)sld.track.x, (int)sld.track.y, (int)sld.track.width, (int)sld.track.height, PX_CARD_ALT);
    DrawRectangleLinesEx(sld.track, 3.0f, PX_BORDER);

    // 彩色进度块（分格像素感）
    float fillW = std::max(0.0f, (sld.track.width - 6.0f) * sld.value);
    if (fillW > 2.0f) {
        DrawRectangle((int)sld.track.x + 3, (int)sld.track.y + 3, (int)fillW, (int)sld.track.height - 6, fillCol);
        // 顶部像素高光条
        DrawRectangle((int)sld.track.x + 3, (int)sld.track.y + 3, (int)fillW, 4, Color{ 255, 255, 255, 110 });
    }

    // 方形像素手柄
    float handleW = 20.0f;
    float handleH = sld.track.height + 12.0f;
    float handleX = sld.track.x + sld.track.width * sld.value - handleW * 0.5f;
    float handleY = sld.track.y - 6.0f;
    DrawPixelPanel({ handleX, handleY, handleW, handleH }, PX_BTN_HOVER, PX_BORDER, 2, 2);

    // 百分比
    char pct[16];
    std::snprintf(pct, sizeof(pct), "%d%%", (int)(sld.value * 100.0f + 0.5f));
    DrawPixelText(pct, sld.track.x + sld.track.width + 20.0f, sld.track.y + (sld.track.height - fontSize) * 0.5f, fontSize, PX_TEXT);
}

static void PixelSliderUpdate(PixelSlider& sld) {
    Vector2 mouse = GetMousePosition();
    Rectangle hitBox = { sld.track.x - 10.0f, sld.track.y - 10.0f, sld.track.width + 20.0f, sld.track.height + 20.0f };

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, hitBox)) {
        sld.dragging = true;
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        sld.dragging = false;
    }

    if (sld.dragging) {
        float val = (mouse.x - sld.track.x) / sld.track.width;
        sld.value = std::max(0.0f, std::min(1.0f, val));
    }

    if (CheckCollisionPointRec(mouse, hitBox)) {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            sld.value = std::max(0.0f, std::min(1.0f, sld.value + wheel * 0.05f));
        }
    }
}

bool UIDrawSettings(GameConfig& config)
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    DrawCozyBackdrop();

    // 返回按钮 + 标题
    bool goBack = DrawPixelButton({ 28.0f, 22.0f, 130.0f, 46.0f }, Tr(TextId::BTN_RETURN), PX_BODY, false, PX_AMBER)
                  || IsKeyPressed(KEY_ESCAPE);

    DrawPixelTextCentered(Tr(TextId::SETTINGS_TITLE), sw * 0.5f, 28.0f, PX_H1, PX_TEXT);

    // 中央设置卡片
    float panelW = std::min(680.0f, sw * 0.78f);
    float panelH = std::min(560.0f, sh * 0.76f);
    Rectangle panel = { (sw - panelW) * 0.5f, 102.0f, panelW, panelH };
    DrawPixelPanel(panel, PX_CARD, PX_BORDER, 3, 6);

    float padX = panel.x + 48.0f;
    float contentW = panel.width - 96.0f;
    float sliderW = contentW - 84.0f;
    float sliderH = 26.0f;

    // 1. 背景音乐滑块
    float musicY = panel.y + 72.0f;
    static PixelSlider musicSlider = { { padX, musicY, sliderW, sliderH }, config.musicVolume, false };
    musicSlider.track = { padX, musicY, sliderW, sliderH };
    musicSlider.value = config.musicVolume;
    PixelSliderUpdate(musicSlider);
    DrawPixelSlider(musicSlider, Tr(TextId::SETTINGS_MUSIC), padX, musicY - 34.0f, PX_BODY, PX_BLUE);

    // 2. 操作音效滑块
    float sfxY = panel.y + 178.0f;
    static PixelSlider sfxSlider = { { padX, sfxY, sliderW, sliderH }, config.sfxVolume, false };
    sfxSlider.track = { padX, sfxY, sliderW, sliderH };
    sfxSlider.value = config.sfxVolume;
    PixelSliderUpdate(sfxSlider);
    DrawPixelSlider(sfxSlider, Tr(TextId::SETTINGS_SFX), padX, sfxY - 34.0f, PX_BODY, PX_AMBER);

    config.musicVolume = musicSlider.value;
    config.sfxVolume   = sfxSlider.value;
    AudioSetMusicVolume(config.musicVolume);
    AudioSetSFXVolume(config.sfxVolume);

    // 3. 界面语言选择（中文 / EN / 日本語）
    float langLabelY = panel.y + 258.0f;
    DrawPixelText(Tr(TextId::SETTINGS_LANGUAGE), padX, langLabelY, PX_BODY, PX_TEXT);

    const char* langs[3] = { Tr(TextId::LANG_ZH), Tr(TextId::LANG_EN), Tr(TextId::LANG_JA) };
    float lbGap = 16.0f;
    float lbW = (contentW - lbGap * 2.0f) / 3.0f;
    float lbY = langLabelY + 36.0f;
    for (int i = 0; i < 3; ++i) {
        Rectangle lr = { padX + i * (lbW + lbGap), lbY, lbW, 48.0f };
        bool isCur = (config.language == i);
        if (DrawPixelButton(lr, langs[i], PX_BODY, isCur, PX_VIOLET)) {
            if (config.language != i) {
                config.language = i;
                SetLanguage(static_cast<Language>(i));
                PixelFontReloadForLanguage(static_cast<Language>(i));
                SaveConfig(config);
            }
        }
    }

    // 4. 全屏开关
    float cbY = panel.y + 392.0f;
    float cbSize = 34.0f;
    Rectangle cbRect = { padX, cbY, cbSize, cbSize };
    Rectangle cbHit = { padX, cbY, 260.0f, cbSize };
    bool cbHover = CheckCollisionPointRec(mouse, cbHit);
    if (cbHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        config.fullscreen = !config.fullscreen;
        ToggleFullscreen();
        UpdateFontSizes();
    }

    DrawPixelPanel(cbRect, config.fullscreen ? PX_GREEN : PX_CARD_ALT, cbHover ? PX_BLUE : PX_BORDER, 3, 2);
    if (config.fullscreen) {
        DrawPixelCheck(cbRect.x + 5.0f, cbRect.y + 5.0f, cbSize - 10.0f, WHITE);
    }
    DrawPixelText(Tr(TextId::SETTINGS_FULLSCREEN), cbRect.x + cbSize + 18.0f, cbRect.y + (cbSize - PX_BODY) * 0.5f, PX_BODY, PX_TEXT);

    return goBack;
}

void SaveConfig(const GameConfig& config)
{
    std::ofstream file("config.dat");
    if (file.is_open()) {
        file << config.fullscreen << '\n'
             << config.musicVolume << '\n'
             << config.sfxVolume << '\n'
             << config.language << '\n';
    }
}

void LoadConfig(GameConfig& config)
{
    std::ifstream file("config.dat");
    if (file.is_open()) {
        file >> config.fullscreen
             >> config.musicVolume
             >> config.sfxVolume;
        int lang = 0;
        if (file >> lang) {
            if (lang >= 0 && lang <= 2) config.language = lang;
        } else {
            config.language = 0; // 默认简体中文
        }
    } else {
        config.language = 0;
    }
    SetLanguage(static_cast<Language>(config.language));
}
