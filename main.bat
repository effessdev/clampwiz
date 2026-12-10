@echo off
g++ main.cpp -o ClampWiz.exe -luser32 -ldwmapi
if %errorlevel% neq 0 (
    pause
    exit /b %errorlevel%
)

cmd /c "ClampWiz.exe"
if %errorlevel% equ -1073741510 exit /b %errorlevel%
if %errorlevel% neq 0 (
    echo ClampWiz.exe exited with code %errorlevel%.
    pause
    exit /b %errorlevel%
)
