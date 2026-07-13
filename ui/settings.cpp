#include "settings.h"
#include "../audio/audio_manager.h"
#include "raylib.h"
#include <cstdio>
#include <fstream>


//滑块结构
struct Slider {
    Rectangle track;
    float value;
    bool dragging;
};

static void DrawSlider(const Slider& sld, const char* label,float labelX, float labelY, int fontSize)
{
    DrawText(label, labelX, labelY, fontSize, TEXT);

    // 轨道
    DrawRectangleRounded(sld.track, 0.5f, 8, LIGHTGRAY);

    // 填充
    float fillW = sld.track.width * sld.value;
    if (fillW < sld.track.height) fillW = sld.track.height;
    DrawRectangleRounded(
        { sld.track.x, sld.track.y, fillW, sld.track.height },
        0.5f, 8, SKYBLUE);

    // 当前位置
    float handleR = sld.track.height * 1.1f;
    float handleX = sld.track.x + fillW;
    float handleY = sld.track.y + sld.track.height * 0.5f;
    DrawCircle(handleX, handleY, handleR, DARKBLUE);
    DrawCircle(handleX, handleY, handleR * 0.7f, SKYBLUE);

    // 百分比
    char pct[8];
    sprintf_s(pct, "%d%%", (int)(sld.value * 100));
    int textW = MeasureText(pct, fontSize);
    DrawText(pct, sld.track.x + sld.track.width + 20, labelY, fontSize, TEXT);
}

static void SliderUpdate(Slider& sld)
{
    Vector2 mouse = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(mouse, sld.track))
       sld.dragging = true;

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
       sld.dragging = false;

    if (sld.dragging)
    {
        float val = (mouse.x - sld.track.x) / sld.track.width;
        if (val < 0.0f) val = 0.0f;
        if (val > 1.0f) val = 1.0f;
        sld.value = val;
    }

    if (CheckCollisionPointRec(mouse, sld.track))
    {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f)
        {
            sld.value += wheel * 0.05f;
            if (sld.value < 0.0f) sld.value = 0.0f;
            if (sld.value > 1.0f) sld.value = 1.0f;
        }
    }
}

bool UIDrawSettings(GameConfig& config)
{
    float sw = GetScreenWidth();
    float sh = GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    // 背景
    DrawRectangle(0, 0, sw, sh, BG);

    // 标题
    std::string title = "SETTINGS";
    int titleW = MeasureText(title.c_str(), LARGE);
    DrawText(title.c_str(), sw / 2 - titleW / 2, LARGE, LARGE, TEXT);

    // 返回按钮
    MenuButton btReturn = { {sw / 20, sh / 15, sw / 5, sh / 15}, "RETURN", BIG };
    bool isReturn = CheckCollisionPointRec(mouse, btReturn.rect);
    DrawMenuButton(btReturn, isReturn);

    // 滑块
    float sliderW = sw * 0.45f;
    float sliderH = sh * 0.04f;
    float sliderX = sw * 0.25f;
    float musicY = sh * 0.35f;
    float sfxY = sh * 0.55f;
    
    //通过static保存拖拽状态
    static Slider musicSlider = { {sliderX, musicY, sliderW, sliderH}, config.musicVolume,false};
    static Slider sfxSlider = { {sliderX, sfxY,sliderW, sliderH}, config.sfxVolume,false};

    //实时更新大小与位置
    musicSlider.track = { sliderX, musicY, sliderW, sliderH };
    musicSlider.value = config.musicVolume;
    sfxSlider.track = { sliderX, sfxY,sliderW, sliderH };
    sfxSlider.value = config.sfxVolume;

    //更新渲染
    SliderUpdate(musicSlider);
    SliderUpdate(sfxSlider);

    DrawSlider(musicSlider, "Music Volume", sliderX, musicY - sliderH * 2.5f, SMALL);
    DrawSlider(sfxSlider, "SFX Volume", sliderX, sfxY - sliderH * 2.5f, SMALL);

    // 回写 + 实时应用
    config.musicVolume = musicSlider.value;
    config.sfxVolume = sfxSlider.value;
    AudioSetMusicVolume(config.musicVolume);
    AudioSetSFXVolume(config.sfxVolume);


    // 全屏
    float cbY = sh * 0.70f;
    float cbSize = sliderH * 1.8f;
    Rectangle cbRect = { sliderX, cbY, cbSize, cbSize };
    bool cbHover = CheckCollisionPointRec(mouse, cbRect);
    bool fullscreenChecked = config.fullscreen;
    if (cbHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        fullscreenChecked = !fullscreenChecked;
        config.fullscreen = fullscreenChecked;
        ToggleFullscreen();
    }

    // 绘制勾选框
    Color cbBorder = cbHover ? SKYBLUE : GRAY;
    Color cbFill = fullscreenChecked ? SKYBLUE : BLANK;
    DrawRectangleRounded(cbRect, 0.15f, 6, cbFill);
    DrawRectangleRoundedLines(cbRect, 0.15f, 6, cbBorder);
    if (fullscreenChecked){
        float cx = cbRect.x + cbRect.width * 0.2f;
        float cy = cbRect.y + cbRect.height * 0.55f;
        DrawLineEx({ cx, cy }, { cbRect.x + cbRect.width * 0.45f, cbRect.y + cbRect.height * 0.75f }, 3, WHITE);
        DrawLineEx({ cbRect.x + cbRect.width * 0.45f, cbRect.y + cbRect.height * 0.75f },
            { cbRect.x + cbRect.width * 0.8f, cbRect.y + cbRect.height * 0.2f }, 3, WHITE);
    }

    // 标签
    DrawText("Fullscreen", cbRect.x + cbRect.width + 15, cbRect.y + (cbSize - SMALL) * 0.5f, SMALL, TEXT);

    // 返回
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isReturn)
        return true;

    return false;
}


void SaveConfig(const GameConfig& config)
{
    std::ofstream file("config.dat");
    if (file.is_open())
    {
        file << config.fullscreen << '\n'
            << config.musicVolume << '\n'
            << config.sfxVolume << '\n';
    }
}

void LoadConfig(GameConfig& config)
{
    std::ifstream file("config.dat");
    if (file.is_open())
    {
        file >> config.fullscreen
            >> config.musicVolume
            >> config.sfxVolume;
    }
}