#pragma once
#include "../core/pipe.h"

/**
 * 根据索引从 JSON 文件加载关卡数据
 *
 * @param index  关卡序号，从 0 开始（0-based:index=0 对应 level_01.json）
 * @return      加载成功返回完整 LevelData；
 *              文件不存在返回空 LevelData（data.name 为空字符串）
 */
LevelData LoadLevelByIndex(int index);

/**
 * 将关卡初始旋转状态拷贝到运行时，并重置所有游戏变量，启动关卡时使用
 *
 * @param data     关卡蓝图（只读，不会被修改）
 * @param runtime  游戏运行时对象（会被修改：清零步数、计时、选中状态、
 *                 标志位，并填充 initialHistory 供重置关卡使用）
 */
void AttachLevelToRuntime(const LevelData& data, GameRuntime& runtime);

/**
 * 保存玩家进度到本地文件
 * @param index  当前已解锁的最高关卡索引（0-based）
 */
void SaveProgress(int index);

/**
 * 读取本地存档，获取已解锁的最高关卡索引
 * @return  已解锁的最高关卡索引（0-based），无存档返回 0
 */
int LoadProgress();
