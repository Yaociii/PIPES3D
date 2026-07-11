#ifndef UI_SCENE_STATE_H
#define UI_SCENE_STATE_H
//游戏界面
struct GamePageState
{
    int page1;    // 首页：0主菜单 1加载选关 2规则 3介绍，-1是退出界面
    int page2;    // 选择关卡页面：0选关列表 1~5对应关卡
    double markTime; // 进入加载页的时间
};

#endif