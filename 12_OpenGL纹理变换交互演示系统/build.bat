@echo off
setlocal
cd /d "%~dp0"

set "CMAKE_EXE=C:\Program Files\CMake\bin\cmake.exe"
set "MINGW_BIN=C:\Users\Lenovo\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"

if not exist "%CMAKE_EXE%" (
    echo CMake not found: %CMAKE_EXE%
    exit /b 1
)

if not exist "%MINGW_BIN%\g++.exe" (
    echo MinGW g++ not found: %MINGW_BIN%\g++.exe
    exit /b 1
)

set "PATH=%MINGW_BIN%;C:\Program Files\CMake\bin;%PATH%"

"%CMAKE_EXE%" -S . -B build -G Ninja ^
    -DCMAKE_MAKE_PROGRAM="%MINGW_BIN%\ninja.exe" ^
    -DCMAKE_C_COMPILER="%MINGW_BIN%\gcc.exe" ^
    -DCMAKE_CXX_COMPILER="%MINGW_BIN%\g++.exe"

if errorlevel 1 exit /b %errorlevel%

"%CMAKE_EXE%" --build build
