#pragma once
#include "raylib.h"
#include "i18n.h"

void PixelFontInit();
void PixelFontReloadForLanguage(Language lang);
void PixelFontShutdown();
const Font& GetPixelFont();
bool IsPixelFontLoaded();

void DrawPixelText(const char* text, float x, float y, float fontSize, Color color);
void DrawPixelTextCentered(const char* text, float centerX, float y, float fontSize, Color color);
void DrawPixelTextShadow(const char* text, float x, float y, float fontSize, Color color, Color shadowColor, float offset = 2.0f);
Vector2 MeasurePixelText(const char* text, float fontSize);
// Word/character-wrapping text drawer inside a fixed width; returns final Y bottom
float DrawPixelTextWrapped(const char* text, float x, float y, float maxWidth, float fontSize, float lineGap, Color color);
