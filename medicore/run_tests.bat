@echo off
echo ========================================
echo   Running MediCore Tests
echo ========================================
echo.

if not exist build\Release\test_engine.exe (
    echo Error: Tests not built! Run build.bat first.
    pause
    exit /b 1
)

echo Running Engine Tests...
echo.
build\Release\test_engine.exe
if errorlevel 1 (
    echo.
    echo Engine tests failed!
    pause
    exit /b 1
)

echo.
echo.
echo Running Conflict Tests...
echo.
build\Release\test_conflicts.exe
if errorlevel 1 (
    echo.
    echo Conflict tests failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo   All tests passed successfully!
echo ========================================
pause
