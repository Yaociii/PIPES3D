#include "audio_manager.h"
#include "raylib.h"

// 音频资源
static Music bgmMenu = { 0 };
static Music bgmGame = { 0 };
static Sound sfxClick = { 0 };
static Sound sfxSelect = { 0 };
static Sound sfxRotate = { 0 };
static Sound sfxComplete = { 0 };
static Sound sfxReset = { 0 };

// 当前音量（模块内部状态）
static float musicVolume = 0.7f;
static float sfxVolume = 1.0f;

void AudioInit()
{
    InitAudioDevice();

    bgmMenu = LoadMusicStream("resources/audio/bgm_menu.mp3");
    bgmGame = LoadMusicStream("resources/audio/bgm_game.mp3");
    sfxClick = LoadSound("resources/audio/sfx_click.wav");
    sfxSelect = LoadSound("resources/audio/sfx_select.wav");
    sfxRotate = LoadSound("resources/audio/sfx_rotate.wav");
    sfxComplete = LoadSound("resources/audio/sfx_complete.wav");
    sfxReset = LoadSound("resources/audio/sfx_reset.wav");

    // 应用当前音量
    SetMusicVolume(bgmMenu, musicVolume);
    SetMusicVolume(bgmGame, musicVolume);
}

void AudioUpdate()
{
    UpdateMusicStream(bgmMenu);
    UpdateMusicStream(bgmGame);
}

// ===== 音量控制 =====

void AudioSetMusicVolume(float vol)
{
    musicVolume = vol;
    SetMusicVolume(bgmMenu, vol);
    SetMusicVolume(bgmGame, vol);
}

void AudioSetSFXVolume(float vol)
{
    sfxVolume = vol;
}

// ===== 背景音乐（不变） =====
void AudioPlayBGM_Menu() { StopMusicStream(bgmGame); PlayMusicStream(bgmMenu); }
void AudioPlayBGM_Game() { StopMusicStream(bgmMenu); PlayMusicStream(bgmGame); }
void AudioStopBGM() { StopMusicStream(bgmMenu); StopMusicStream(bgmGame); }

// ===== 音效（播放前应用当前音量）=====

void AudioPlaySFX_Click()
{
    SetSoundVolume(sfxClick, sfxVolume);
    PlaySound(sfxClick);
}

void AudioPlaySFX_Select()
{
    SetSoundVolume(sfxSelect, sfxVolume);
    PlaySound(sfxSelect);
}

void AudioPlaySFX_Rotate()
{
    SetSoundVolume(sfxRotate, sfxVolume);
    PlaySound(sfxRotate);
}

void AudioPlaySFX_Complete()
{
    SetSoundVolume(sfxComplete, sfxVolume);
    PlaySound(sfxComplete);
}

void AudioPlaySFX_Reset()
{
    SetSoundVolume(sfxReset, sfxVolume);
    PlaySound(sfxReset);
}

// ===== 清理 =====
void AudioClose()
{
    UnloadMusicStream(bgmMenu);
    UnloadMusicStream(bgmGame);
    UnloadSound(sfxClick);
    UnloadSound(sfxSelect);
    UnloadSound(sfxRotate);
    UnloadSound(sfxComplete);
    UnloadSound(sfxReset);
    CloseAudioDevice();
}