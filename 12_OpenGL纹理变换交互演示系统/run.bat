@echo off
setlocal
cd /d "%~dp0"

set "MINGW_BIN=C:\Users\Lenovo\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
set "PATH=%MINGW_BIN%;%PATH%"

if not exist "build\OpenGLTransformTexture.exe" (
    echo Program not found. Run build.bat first.
    exit /b 1
)

build\OpenGLTransformTexture.exe
if errorlevel 1 (
    echo.
    echo Program exited with an error. Press any key to close this window.
    pause >nul
)
