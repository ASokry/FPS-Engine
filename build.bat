@echo off
cd /d "%~dp0"

where cmake >nul 2>nul
if errorlevel 1 (
    echo CMake was not found. Install it and add it to PATH.
    pause
    exit /b 1
)

rem CMake wants forward slashes
set "ROOT=%cd:\=/%"

cmake -S . -B out/release -DCMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE="%ROOT%/out/release"
if errorlevel 1 goto failed

cmake --build out/release --config Release --parallel
if errorlevel 1 goto failed

echo.
echo Done: out\release\FPSGameEngine.exe
pause
exit /b 0

:failed
echo.
echo Build failed.
pause
exit /b 1