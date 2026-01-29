@echo off
echo ========================================
echo   Building MediCore C++ Engine
echo ========================================
echo.

REM Create build directory
if not exist build mkdir build
cd build

REM Run CMake
echo Configuring with CMake...
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo.
    echo CMake configuration failed!
    echo If you don't have CMake or Visual Studio installed:
    echo   1. Install CMake from https://cmake.org/download/
    echo   2. Install Visual Studio 2022 or use MinGW
    echo.
    pause
    exit /b 1
)

REM Build the project
echo.
echo Building project...
cmake --build . --config Release
if errorlevel 1 (
    echo.
    echo Build failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo   Build completed successfully!
echo ========================================
echo.
echo Executables are in: build\Release\
echo   - medicore_server.exe
echo   - test_engine.exe
echo   - test_conflicts.exe
echo.

cd ..
pause
