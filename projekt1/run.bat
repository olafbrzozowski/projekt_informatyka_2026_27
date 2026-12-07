@echo off
setlocal
cd /d "%~dp0"
set "GXX=C:\Users\olafb\Downloads\winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2\mingw64\bin\g++.exe"
set "SFML=C:\Users\olafb\Downloads\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0"
for %%I in ("%GXX%") do set "MINGW_BIN=%%~dpI"

"%GXX%" -g -std=c++17 -I"%SFML%\include" "%~dp0main.cpp" "%~dp0Game.cpp" "%~dp0Paletka.cpp" "%~dp0Pilka.cpp" "%~dp0Stone.cpp" "%~dp0Gamestate.cpp" -o "%~dp0app.exe" -L"%SFML%\lib" -lsfml-graphics -lsfml-window -lsfml-system
if errorlevel 1 (
    echo Kompilacja nie powiodla sie.
    pause
    exit /b 1
)

set "PATH=%SFML%\bin;%MINGW_BIN%;%PATH%"
"%~dp0app.exe"
set "APP_EXIT_CODE=%ERRORLEVEL%"
pause
exit /b %APP_EXIT_CODE%
