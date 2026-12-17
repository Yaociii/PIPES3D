#pragma once

// 初始化音频设备，加载所有音频资源
// 应在 InitWindow() 之后、主循环之前调用
void AudioInit();

// 每帧调用（流式背景音乐需要）
void AudioUpdate();

// 背景音乐控制
void AudioPlayBGM_Menu();      // 主菜单/选关背景音乐
void AudioPlayBGM_Game();      // 游戏进行中背景音乐
void AudioPlayBGM_Complete();   // 通关界面背景音乐
void AudioStopBGM();

// 音效控制（一次性播放）
void AudioPlaySFX_Select();     // 选中管道
void AudioPlaySFX_PageTurn();    // 页面改变
void AudioPlaySFX_Rotate();    // 管道旋转
void AudioPlaySFX_Complete();  // 通关
void AudioPlaySFX_Reset();     // 重置关卡
void AudioPlaySFX_LockHit(int hitCount); // 撬锁敲击（音高随连击次数递进升高）
void AudioPlaySFX_LockBreak();           // 锁崩解解锁音效

// 音量控制
void AudioSetMusicVolume(float vol);   // 0.0 ~ 1.0
void AudioSetSFXVolume(float vol);     // 0.0 ~ 1.0

// 释放所有音频资源
void AudioClose();