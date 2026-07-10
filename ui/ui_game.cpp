#include"ui_game.h"


void game(GamePageState& state,MenuButton& choosePose)
{
	//放计时器
	//放一个游戏界面；
	
	//放一个pose按钮；
	Vector2 mouse=GetMousePosition();
	bool isChoosePose= CheckCollisionPointRec(mouse, choosePose.rect);
	Button(choosePose, isChoosePose);
	if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)&&isChoosePose)
	{
		state.page2 = 0;
	}

}