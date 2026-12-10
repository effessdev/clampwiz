#include <dwmapi.h>
#include <iostream>
#include <windows.h>
#include <winuser.h>

// Work area height of the primary monitor (screen minus taskbar/appbars),
// captured once at startup. Stored in physical pixels because
// SetProcessDPIAware() is called before it's read, which keeps it in the
// same coordinate space as DwmGetWindowAttribute's DWMWA_EXTENDED_FRAME_BOUNDS.
static int g_workAreaHeight = 0;
static int g_lastVisibleHeight = 0;

void CALLBACK WinEventProc(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD threadId,
                           DWORD eventThread) {
  if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
    return;

  if (event == EVENT_SYSTEM_MOVESIZESTART) {

    // Actual window height will be larger than the visible window height
    // because the invisible frame for resizing (6px extra height on my
    // laptop). So, we need to get only the visible height.

    RECT visibleRect{};
    HRESULT hr = DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                       &visibleRect, sizeof(visibleRect));
    if (!SUCCEEDED(hr)) {
      std::cerr << "Failed to get visible window height" << std::endl;
      return;
    }
    g_lastVisibleHeight = visibleRect.bottom - visibleRect.top;

    std::cout << "g_lastVisibleHeight was set" << std::endl;
    return;
  }

  if (event == EVENT_SYSTEM_MOVESIZEEND) {

    // Do not set height if the window wasn't snapped
    if (g_lastVisibleHeight < g_workAreaHeight - 1 ||
        g_lastVisibleHeight > g_workAreaHeight + 1) {
      std::cout << "Window wasn't snapped" << std::endl;
      return;
    }

    RECT visibleRect{};
    HRESULT hr = DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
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
    int targetVisible =
        (g_workAreaHeight * 92) / 100; // integer math (no float)
    int targetOuter = targetVisible + overhead;

    std::cout << "Setting window height to " << targetOuter << "px"
              << std::endl;

    SetWindowPos(hwnd, nullptr, 0, 0, outerWidth, targetOuter,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
  }
}

int main() {
  // Declare the process DPI-aware so DwmGetWindowAttribute, GetWindowRect,
  // and SystemParametersInfo all report physical pixels. Without this, the
  // process is DPI-virtualized at 125% scaling and the numbers disagree.
  SetProcessDPIAware();

  RECT wa;
  SystemParametersInfo(SPI_GETWORKAREA, 0, &wa, 0);
  g_workAreaHeight = wa.bottom - wa.top;
  std::cout << "Work area height: " << g_workAreaHeight << std::endl;

  HWINEVENTHOOK hHook =
      SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZESTART,
                      nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

  if (!hHook) {
    std::cerr << "Failed to set WinEventHook" << std::endl;
  }

  HWINEVENTHOOK hhHook =
      SetWinEventHook(EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND,
                      nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

  if (!hhHook) {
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