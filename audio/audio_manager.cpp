#include "audio_manager.h"
#include "raylib.h"

// 音频资源
static Music bgmMenu = { 0 };
static Music bgmGame = { 0 };
static Music bgmComplete = { 0 };
static Sound sfxSelect = { 0 };
static Sound sfxPageTurn = { 0 };
static Sound sfxRotate = { 0 };
static Sound sfxComplete = { 0 };
static Sound sfxReset = { 0 };

// 当前音量（模块内部状态）
static float musicVolume = 0.7f;
static float sfxVolume = 1.0f;

void AudioInit()
{
    InitAudioDevice();

    bgmMenu = LoadMusicStream("audio/res/BGM_Menu.mp3");
    bgmGame = LoadMusicStream("audio/res/BGM_Playing.mp3");
    bgmComplete = LoadMusicStream("audio/res/BGM_Complete.mp3");
    sfxSelect = LoadSound("audio/res/Select.wav");
    sfxPageTurn = LoadSound("audio/res/Page_Turn.wav");
    sfxRotate = LoadSound("audio/res/Rotate.wav");
    sfxComplete = LoadSound("audio/res/Congratulation_funny.wav");
    sfxReset = LoadSound("audio/res/Reload.wav");

    // 应用当前音量
    SetMusicVolume(bgmMenu, musicVolume);
    SetMusicVolume(bgmGame, musicVolume);
    SetMusicVolume(bgmComplete, musicVolume);
}

void AudioUpdate()
{
    UpdateMusicStream(bgmMenu);
    UpdateMusicStream(bgmGame);
    UpdateMusicStream(bgmComplete);
}

// 音量控制 

void AudioSetMusicVolume(float vol)
{
    musicVolume = vol;
    SetMusicVolume(bgmMenu, vol);
    SetMusicVolume(bgmGame, vol);
    SetMusicVolume(bgmComplete, vol);
}

void AudioSetSFXVolume(float vol)
{
    sfxVolume = vol;
}

// 背景音乐 
void AudioPlayBGM_Menu() { 
    StopMusicStream(bgmGame);
    StopMusicStream(bgmComplete);
    SeekMusicStream(bgmMenu, 0.0f);
    PlayMusicStream(bgmMenu); 
}
void AudioPlayBGM_Game() { 
    StopMusicStream(bgmMenu);
    StopMusicStream(bgmComplete);
    SeekMusicStream(bgmGame, 0.0f);
    PlayMusicStream(bgmGame); 
}
void AudioPlayBGM_Complete() {
    StopMusicStream(bgmMenu);
    StopMusicStream(bgmGame);
    SeekMusicStream(bgmComplete, 0.0f);
    PlayMusicStream(bgmComplete);
}
void AudioStopBGM() { 
    StopMusicStream(bgmMenu);
    StopMusicStream(bgmGame);
    StopMusicStream(bgmComplete);
}

// 音效（播放前应用当前音量）

void AudioPlaySFX_Select()
{
    SetSoundVolume(sfxSelect, sfxVolume);
    PlaySound(sfxSelect);
}

void AudioPlaySFX_PageTurn()
{
    SetSoundPitch(sfxPageTurn, 1.0f);
    SetSoundVolume(sfxPageTurn, sfxVolume);
    PlaySound(sfxPageTurn);
}

void AudioPlaySFX_Rotate()
{
    SetSoundPitch(sfxRotate, 1.0f);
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
    SetSoundPitch(sfxReset, 1.0f);
    SetSoundVolume(sfxReset, sfxVolume);
    PlaySound(sfxReset);
}

void AudioPlaySFX_LockHit(int hitCount)
{
    float pitch = 0.88f + static_cast<float>(hitCount) * 0.16f;
    if (pitch > 1.75f) pitch = 1.75f;
    SetSoundPitch(sfxRotate, pitch);
    SetSoundVolume(sfxRotate, sfxVolume);
    PlaySound(sfxRotate);
}

void AudioPlaySFX_LockBreak()
{
    SetSoundPitch(sfxReset, 1.32f);
    SetSoundVolume(sfxReset, sfxVolume);
    PlaySound(sfxReset);

    SetSoundPitch(sfxPageTurn, 1.38f);
    SetSoundVolume(sfxPageTurn, sfxVolume * 0.9f);
    PlaySound(sfxPageTurn);
}

// 清理 
void AudioClose()
{
    UnloadMusicStream(bgmMenu);
    UnloadMusicStream(bgmGame);
    UnloadMusicStream(bgmComplete);
    UnloadSound(sfxSelect);
    UnloadSound(sfxPageTurn);
    UnloadSound(sfxRotate);
    UnloadSound(sfxComplete);
    UnloadSound(sfxReset);
    CloseAudioDevice();
}