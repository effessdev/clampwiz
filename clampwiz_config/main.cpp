#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>

#define WIDGET_HEIGHT 24
#define WIDGET_WIDTH 150
#define MARGIN 20
#define GAP 10

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                            LPARAM lParam) {
  switch (uMsg) {
  case WM_DESTROY:
    PostQuitMessage(0);
    return 0;

  case WM_PAINT: {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    FillRect(hdc, &ps.rcPaint,
             reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1));
    EndPaint(hwnd, &ps);
    return 0;
  }
  }

  return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(
    HINSTANCE hInstance,     // Handle to current instance
    HINSTANCE hPrevInstance, // Handle to Previous Instance
    PWSTR pCmdLine,          // Pointer to command line
    int nCmdShow // number Command Show (initial window show state)
) {
  (void)hPrevInstance;
  (void)pCmdLine;

  const wchar_t CLASS_NAME[] =
      L"NativeWin32EmptyWindowClass"; // wide character

  WNDCLASS wc = {}; // Window Class

  // long pointer to function Window Procedure
  wc.lpfnWndProc = WindowProc;

  wc.hInstance = hInstance;

  // long pointer to string zero-terminated Class Name
  wc.lpszClassName = CLASS_NAME;

  // handle to Cursor; Identifier for Cursor Arrow
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

  // handle to brush Background; Handle to Brush
  wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

  RegisterClass(&wc);

  // Handle to Window; Create Window Extended
  HWND hwnd = CreateWindowEx(
      0, CLASS_NAME, L"ClampWiz Config",
      WS_OVERLAPPEDWINDOW,          // Window Style Overlapped Window
      CW_USEDEFAULT, CW_USEDEFAULT, // Create Window Use Default
      800, 600, nullptr, nullptr, hInstance, nullptr);

  if (hwnd == nullptr) {
    return 0;
  }

  CreateWindowEx(0, L"STATIC", L"MAX_HEIGHT_PCT",
                 WS_CHILD | WS_VISIBLE, MARGIN, MARGIN, WIDGET_WIDTH,
                 WIDGET_HEIGHT, hwnd, nullptr, hInstance, nullptr);

  CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"",
                 WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                 MARGIN, MARGIN + GAP + WIDGET_HEIGHT, WIDGET_WIDTH,
                 WIDGET_HEIGHT, hwnd, nullptr, hInstance, nullptr);

  CreateWindowEx(0, L"BUTTON", L"Save",
                 WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, MARGIN,
                 MARGIN + 2 * GAP + 2 * WIDGET_HEIGHT, WIDGET_WIDTH,
                 WIDGET_HEIGHT, hwnd, nullptr, hInstance, nullptr);

  ShowWindow(hwnd, nCmdShow);
  UpdateWindow(hwnd);

  MSG msg = {};
  while (GetMessage(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  return static_cast<int>(msg.wParam);
}
