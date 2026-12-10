#include <iostream>
#include <windows.h>

void CALLBACK WinEventProc(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD threadId,
                           DWORD eventThread) {
  if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
    return;

  if (event == EVENT_SYSTEM_MOVESIZESTART) {
    RECT r;
    if (GetWindowRect(hwnd, &r)) {
      int h = r.bottom - r.top;
      std::cout << "Dragging window with height " << h << std::endl;
    }
  }
}

int main() {
  RECT wa;
  SystemParametersInfo(SPI_GETWORKAREA, 0, &wa, 0);
  int workHeight = wa.bottom - wa.top;
  std::cout << "Work area height: " << workHeight << std::endl;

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