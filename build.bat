@echo off
REM ==== Build the Zakat Calculator on Windows (needs g++ / MinGW) ====
cd /d "%~dp0"
echo Compiling...
g++ -std=c++17 -O2 -Wall src\main.cpp src\Assets.cpp src\ZakatCalculator.cpp src\FormData.cpp src\HttpServer.cpp -o ZakatCalculator.exe -lws2_32 -static
if errorlevel 1 (
    echo.
    echo BUILD FAILED. Read the error above. See docs\GUIDE_BANGLA.md - Troubleshooting.
    pause
    exit /b 1
)
echo.
echo BUILD OK. Starting the program...
ZakatCalculator.exe
