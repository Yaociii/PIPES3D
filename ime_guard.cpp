#pragma comment(lib, "imm32.lib")
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define Rectangle _WIN_Rect
#define CloseWindow _WIN_CloseWin
#define ShowCursor _WIN_ShowCur

#include <windows.h>
#include <imm.h>

#undef Rectangle
#undef CloseWindow
#undef ShowCursor

#include "ime_guard.h"

void DisableGameInputEditor(void* windowHandle)
{
    HWND hWnd = (HWND)windowHandle;
    // 关键：必须先获取 HIMC 输入法上下文
    HIMC hImc = ImmGetContext(hWnd);
    if (hImc)
    {
        ImmSetOpenStatus(hImc, FALSE);
        ImmAssociateContext(hWnd, nullptr);
        ImmReleaseContext(hWnd, hImc);
    }
}