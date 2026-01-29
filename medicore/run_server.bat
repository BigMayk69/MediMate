@echo off
echo ========================================
echo   Starting MediCore Server
echo ========================================
echo.

if not exist build\Release\medicore_server.exe (
    echo Error: Server not built! Run build.bat first.
    pause
    exit /b 1
)

REM Run the server with the rules file
build\Release\medicore_server.exe data\rules.json
