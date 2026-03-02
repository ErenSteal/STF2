@echo off
cd /d "%~dp0"
title STF Dashboard
net session >nul 2>&1
if %errorlevel% neq 0 (
    powershell -Command "Start-Process '%~f0' -Verb RunAs"
    exit /b
)
echo Starting STF Dashboard...
if exist STF.exe (
    if not exist glfw3.dll (
        echo WARNING: glfw3.dll missing! Trying to copy from build...
        if exist build\bin\Release\glfw3.dll (
            copy /y build\bin\Release\glfw3.dll .
        ) else (
            echo ERROR: glfw3.dll not found! Please run build.bat first.
            pause
            exit /b 1
        )
    )
    start "" STF.exe
) else (
    echo ERROR: STF.exe not found! Please run build.bat first.
    pause
    exit /b 1
)
