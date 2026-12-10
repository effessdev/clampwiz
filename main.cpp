#include <iostream>
#include <windows.h>

void CALLBACK WinEventProc(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD threadId,
                           DWORD eventThread) {
  if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
    return;

  if (event == EVENT_SYSTEM_MOVESIZESTART) {
    std::cout << "A window is being dragged :)" << std::endl;
  }
}

int main() {
  HWINEVENTHOOK hHook =
      SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZESTART,
                      nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

  if (!hHook) {
    std::cerr << "Failed to set WinEventHook" << std::endl;
  }

  MSG msg;
  while (GetMessage(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  UnhookWinEvent(hHook);
  return 0;
}