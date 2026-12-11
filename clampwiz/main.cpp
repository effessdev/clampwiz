#include <dwmapi.h>
#include <iostream>
#include <windows.h>
#include <winuser.h>

#define MAX_VISIBLE_HEIGHT_PCT 92

// Work area height of the primary monitor (screen minus
// taskbar/appbars), captured once at startup. Stored in physical
// pixels because SetProcessDPIAware() is called before it's read,
// which keeps it in the same coordinate space as
// DwmGetWindowAttribute's DWMWA_EXTENDED_FRAME_BOUNDS.
static int g_workAreaHeight = 0;

using IsWindowArrangedFn = BOOL(WINAPI *)(HWND);

BOOL CheckWindowArranged(HWND hwnd) {
  HMODULE user32 = GetModuleHandleW(L"user32.dll");
  if (!user32)
    return FALSE;

  auto fn = reinterpret_cast<IsWindowArrangedFn>(
      GetProcAddress(user32, "IsWindowArranged"));
  return fn ? fn(hwnd) : FALSE;
}

void CALLBACK WinEventProc(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild,
                           DWORD threadId, DWORD eventThread) {
  if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
    return;

  if (event == EVENT_SYSTEM_MOVESIZEEND) {
    // Skip if the window is being snapped
    if (CheckWindowArranged(hwnd)) {
      std::cout << "Didn't set height: window is being snapped"
                << std::endl;
      return;
    }

    RECT visibleRect{};
    HRESULT hr =
        DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                              &visibleRect, sizeof(visibleRect));
    if (!SUCCEEDED(hr)) {
      std::cerr << "Failed to get visible window height" << std::endl;
      return;
    }
    int visibleHeight = visibleRect.bottom - visibleRect.top;

    RECT outerRect{};
    GetWindowRect(hwnd, &outerRect);
    int outerHeight = outerRect.bottom - outerRect.top;
    int outerWidth = outerRect.right - outerRect.left;
    int overhead = outerHeight - visibleHeight; // ~6-8px
    int targetVisible = (g_workAreaHeight * MAX_VISIBLE_HEIGHT_PCT) /
                        100; // integer math (no float)
    int targetOuter = targetVisible + overhead;

    // Skip if already small
    if (visibleHeight <= targetVisible) {
      std::cout << "Skipped: already <= max height" << std::endl;
      return;
    }

    std::cout << "Setting window height to " << targetOuter << "px"
              << std::endl;

    SetWindowPos(hwnd, nullptr, 0, 0, outerWidth, targetOuter,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
  }
}

int main() {
  // Declare the process DPI-aware so DwmGetWindowAttribute,
  // GetWindowRect, and SystemParametersInfo all report physical
  // pixels. Without this, the process is DPI-virtualized at 125%
  // scaling and the numbers disagree.
  SetProcessDPIAware();

  RECT wa;
  SystemParametersInfo(SPI_GETWORKAREA, 0, &wa, 0);
  g_workAreaHeight = wa.bottom - wa.top;
  std::cout << "Work area height: " << g_workAreaHeight << std::endl;

  HWINEVENTHOOK hHook = SetWinEventHook(
      EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND, nullptr,
      WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

  if (!hHook) {
    std::cerr << "Failed to set WinEventHook" << std::endl;
  }

  std::cout << "Waiting for events..." << std::endl;

  MSG msg;
  while (GetMessage(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  UnhookWinEvent(hHook);
  return 0;
}
