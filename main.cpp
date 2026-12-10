#include <dwmapi.h>
#include <iostream>
#include <windows.h>

// Work area height of the primary monitor (screen minus taskbar/appbars),
// captured once at startup. Stored in physical pixels because
// SetProcessDPIAware() is called before it's read, which keeps it in the
// same coordinate space as DwmGetWindowAttribute's DWMWA_EXTENDED_FRAME_BOUNDS.
static int g_workAreaHeight = 0;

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
    if (SUCCEEDED(hr)) {
      int visibleHeight = visibleRect.bottom - visibleRect.top;
      std::cout << "Visible height: " << visibleHeight << std::endl;
    }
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

  std::cout << "Waiting for events..." << std::endl;

  MSG msg;
  while (GetMessage(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  UnhookWinEvent(hHook);
  return 0;
}