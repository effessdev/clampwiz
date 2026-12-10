g++ main.cpp -o ClampWiz.exe -luser32 -ldwmapi
if %errorlevel% neq 0 (
    pause
    exit /b
)
ClampWiz.exe
if %errorlevel% neq 0 (
    echo ClampWiz.exe exited with code %errorlevel%.
    pause
    exit /b %errorlevel%
)
