#include"hud.h"
extern int LARGE;
extern int BIG;
extern int MIDDLE;
extern int SMALL ;

void DrawHUD(float passTime, int step, int level)
{
	static float startTime = INFINITY;
	startTime = std::min(passTime, startTime);
	float sw = GetScreenWidth();
	float sh = GetScreenHeight();
	Rectangle hud1 = { 0, 0, sw,sh / 10 };
	DrawRectangleRounded(hud1, BTN_ROUND_RATE, ROUND_SEGMENTS, Color{0, 0, 0, 45});
	char levelbuf[32];
	char timebuf[32];
	char stepbuf[32];
	sprintf_s(levelbuf, "LEVEL: %d ", level);
	sprintf_s(timebuf, "TIME: %.2f ", passTime);
	sprintf_s(stepbuf, "STEP: %d ", step);
	DrawText(levelbuf, sw / 20, (hud1.height - MIDDLE) / 2, MIDDLE, TEXT);
	DrawText(timebuf, sw *7/20, (hud1.height - MIDDLE) / 2, MIDDLE, TEXT);
	DrawText(stepbuf,sw*13/20,(hud1.height-MIDDLE)/2, MIDDLE, TEXT);


	Rectangle hud2 = { 0, sh * 9 / 10, sw,sh / 10 };
	DrawRectangleRounded(hud2, BTN_ROUND_RATE, ROUND_SEGMENTS, Color{ 0, 0, 0, 45 });
	DrawText("(", sw / 80, hud2.y + (hud2.height - MIDDLE) / 2, MIDDLE, BLACK);
	DrawText("x", sw / 80 + MIDDLE, hud2.y+(hud2.height - MIDDLE) / 2, MIDDLE, RED);
	DrawText(",", sw / 80 + MIDDLE*2, hud2.y+(hud2.height - MIDDLE) / 2, MIDDLE, BLACK);	
	DrawText("y", sw / 80 + MIDDLE * 3, hud2.y+(hud2.height - MIDDLE) / 2, MIDDLE, GREEN);
	DrawText(",", sw / 80 + MIDDLE * 4, hud2.y+(hud2.height - MIDDLE) / 2, MIDDLE, BLACK);
	DrawText("z", sw / 80 + MIDDLE * 5, hud2.y+(hud2.height - MIDDLE) / 2, MIDDLE, BLUE);
	DrawText(")", sw / 80 + MIDDLE * 6, hud2.y+(hud2.height - MIDDLE) / 2, MIDDLE, BLACK);
	DrawText("P:  PAUSE", sw * 6 / 20,hud2.y+ (hud2.height - SMALL) / 2, SMALL, BLACK);
	DrawText("R:  RESTART", sw * 10 / 20, hud2.y+(hud2.height - SMALL) / 2, SMALL, BLACK);
	DrawText("F11:  FULL_SCREEN", sw * 14 / 20, hud2.y + (hud2.height - SMALL) / 2, SMALL, BLACK);
	int gapTime = passTime - startTime;

	if (gapTime <= 2)
	{
		Rectangle popup = {};
		std::string text1 = "Please Switch to English input ";
		int textLen = MeasureText(text1.c_str(), BIG);
		DrawText(text1.c_str(), sw / 2 -textLen/2, 7*sh / 8 - BIG / 2, BIG, TEXT);
	}

}