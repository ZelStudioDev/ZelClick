@echo off
cd /d "%~dp0"
where cl.exe >nul 2>nul || (echo Run this in the x64 Native Tools Command Prompt for Visual Studio. & exit /b 1)
rc /nologo zelclick.rc || exit /b 1
cl /std:c11 /nologo /O2 /utf-8 /W3 /MT zelclick.c zelclick.res user32.lib gdi32.lib dwmapi.lib /Fe:ZelClick.exe /link /SUBSYSTEM:WINDOWS
