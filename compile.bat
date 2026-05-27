@echo off
echo ========================================
echo Compiling SearchEngine (Quick Build)
echo ========================================
echo.

REM Create output directories
if not exist bin mkdir bin
if not exist bin\config mkdir bin\config
if not exist bin\resources mkdir bin\resources

echo Compiling source files...
g++ -std=c++17 -Wall -Wextra -Iinclude ^
    src/InvertedIndex.cpp ^
    src/SearchServer.cpp ^
    src/ConverterJSON.cpp ^
    src/main.cpp ^
    -o bin/search_engine.exe

if %errorlevel% neq 0 (
    echo.
    echo ========================================
    echo Compilation FAILED!
    echo ========================================
    echo.
    echo Please check the error messages above.
    pause
    exit /b 1
)

echo.
echo Copying configuration files...
xcopy /Y /Q config\*.json bin\config\ >nul 2>&1
xcopy /Y /Q resources\*.txt bin\resources\ >nul 2>&1

echo.
echo ========================================
echo Compilation SUCCESSFUL!
echo ========================================
echo.
echo Executable: bin\search_engine.exe
echo.
echo To run the program:
echo   cd bin
echo   search_engine.exe
echo.

pause
