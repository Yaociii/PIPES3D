#include "font_manager.h"
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <string>
#include <cmath>
#include <cstdio>

namespace {

Font g_pixelFont = { 0 };
bool g_fontLoaded = false;
Language g_loadedLang = Language::ZH;
bool g_isTruePixelFont = false;

std::vector<int> ExtractUniqueCodepoints(const std::string& utf8) {
    int count = 0;
    int* raw = LoadCodepoints(utf8.c_str(), &count);
    std::unordered_set<int> seen;
    std::vector<int> unique;
    unique.reserve(count);
    if (raw) {
        for (int i = 0; i < count; ++i) {
            if (raw[i] > 0 && seen.insert(raw[i]).second) {
                unique.push_back(raw[i]);
            }
        }
        UnloadCodepoints(raw);
    }
    std::sort(unique.begin(), unique.end());
    return unique;
}

bool TryLoadFontPath(const char* path, int baseSize, const std::vector<int>& cps, bool pointFilter) {
    if (!FileExists(path)) return false;
    Font f = LoadFontEx(path, baseSize, cps.data(), static_cast<int>(cps.size()));
    if (f.texture.id == 0 || f.glyphCount == 0) {
        return false;
    }
    SetTextureFilter(f.texture, pointFilter ? TEXTURE_FILTER_POINT : TEXTURE_FILTER_BILINEAR);
    if (g_fontLoaded && g_pixelFont.texture.id != GetFontDefault().texture.id) {
        UnloadFont(g_pixelFont);
    }
    g_pixelFont = f;
    g_fontLoaded = true;
    g_isTruePixelFont = pointFilter;
    return true;
}

} // namespace

void PixelFontInit() {
    PixelFontReloadForLanguage(GetLanguage());
}

void PixelFontReloadForLanguage(Language lang) {
    if (g_fontLoaded && g_loadedLang == lang) return;
    g_loadedLang = lang;

    std::string allText = CollectAllLocalizedGlyphText();
    std::vector<int> cps = ExtractUniqueCodepoints(allText);

    // Preferred bundled Fusion Pixel 12px font (loaded at 24px = 2x crisp pixel grid)
    const char* primary = (lang == Language::JA)
        ? "ui/res/fonts/fusion-pixel-12px-proportional-ja.ttf"
        : "ui/res/fonts/fusion-pixel-12px-proportional-zh_hans.ttf";
    const char* secondary = "ui/res/fonts/fusion-pixel-12px-proportional-zh_hans.ttf";
    const char* altPixel = "ui/res/fonts/pixel_font.ttf";

    if (TryLoadFontPath(primary, 24, cps, true)) return;
    if (TryLoadFontPath(secondary, 24, cps, true)) return;
    if (TryLoadFontPath(altPixel, 24, cps, true)) return;

    // Fallback to Windows system CJK fonts if bundled font is absent
    const char* winPrimary = (lang == Language::JA)
        ? "C:/Windows/Fonts/YuGothM.ttc"
        : "C:/Windows/Fonts/msyh.ttc";
    if (TryLoadFontPath(winPrimary, 28, cps, false)) return;
    if (TryLoadFontPath("C:/Windows/Fonts/msyh.ttc", 28, cps, false)) return;
    if (TryLoadFontPath("C:/Windows/Fonts/simhei.ttf", 28, cps, false)) return;

    g_pixelFont = GetFontDefault();
    g_fontLoaded = true;
    g_isTruePixelFont = true;
}

void PixelFontShutdown() {
    if (g_fontLoaded && g_pixelFont.texture.id != GetFontDefault().texture.id) {
        UnloadFont(g_pixelFont);
    }
    g_pixelFont = { 0 };
    g_fontLoaded = false;
}

const Font& GetPixelFont() {
    if (!g_fontLoaded) PixelFontInit();
    return g_pixelFont;
}

bool IsPixelFontLoaded() {
    return g_fontLoaded;
}

static float GetSpacingFor(float fontSize) {
    return g_isTruePixelFont ? std::max(1.0f, std::round(fontSize / 16.0f)) : 1.0f;
}

Vector2 MeasurePixelText(const char* text, float fontSize) {
    if (!text || text[0] == '\0') return { 0.0f, fontSize };
    const Font& f = GetPixelFont();
    return MeasureTextEx(f, text, fontSize, GetSpacingFor(fontSize));
}

void DrawPixelText(const char* text, float x, float y, float fontSize, Color color) {
    if (!text || text[0] == '\0') return;
    const Font& f = GetPixelFont();
    DrawTextEx(f, text, { std::round(x), std::round(y) }, fontSize, GetSpacingFor(fontSize), color);
}

void DrawPixelTextCentered(const char* text, float centerX, float y, float fontSize, Color color) {
    Vector2 sz = MeasurePixelText(text, fontSize);
    DrawPixelText(text, centerX - sz.x * 0.5f, y, fontSize, color);
}

void DrawPixelTextShadow(const char* text, float x, float y, float fontSize, Color color, Color shadowColor, float offset) {
    DrawPixelText(text, x + offset, y + offset, fontSize, shadowColor);
    DrawPixelText(text, x, y, fontSize, color);
}

// UTF-8 safe line wrapper (breaks nicely on spaces for EN and per-character for CJK)
float DrawPixelTextWrapped(const char* text, float x, float y, float maxWidth, float fontSize, float lineGap, Color color) {
    if (!text || text[0] == '\0') return y;

    std::string input(text);
    std::string currentLine;
    float curY = y;

    size_t i = 0;
    while (i < input.size()) {
        if (input[i] == '\n') {
            DrawPixelText(currentLine.c_str(), x, curY, fontSize, color);
            currentLine.clear();
            curY += fontSize + lineGap;
            ++i;
            continue;
        }

        // Determine next token: either an ASCII word or a single UTF-8 glyph
        size_t start = i;
        unsigned char ch = static_cast<unsigned char>(input[i]);
        if (ch < 0x80 && ch != ' ') {
            while (i < input.size() && static_cast<unsigned char>(input[i]) < 0x80 &&
                   input[i] != ' ' && input[i] != '\n') {
                ++i;
            }
            if (i < input.size() && input[i] == ' ') ++i;
        } else if (ch == ' ') {
            ++i;
        } else {
            // Multi-byte UTF-8 character
            if ((ch & 0xE0) == 0xC0) i += 2;
            else if ((ch & 0xF0) == 0xE0) i += 3;
            else if ((ch & 0xF8) == 0xF0) i += 4;
            else ++i;
            if (i > input.size()) i = input.size();
        }

        std::string token = input.substr(start, i - start);
        std::string candidate = currentLine + token;
        if (!currentLine.empty() && MeasurePixelText(candidate.c_str(), fontSize).x > maxWidth) {
            DrawPixelText(currentLine.c_str(), x, curY, fontSize, color);
            curY += fontSize + lineGap;
            // Trim leading space on wrapped line
            if (!token.empty() && token[0] == ' ') token.erase(token.begin());
            currentLine = token;
        } else {
            currentLine = candidate;
        }
    }

    if (!currentLine.empty()) {
        DrawPixelText(currentLine.c_str(), x, curY, fontSize, color);
        curY += fontSize + lineGap;
    }
    return curY;
}
