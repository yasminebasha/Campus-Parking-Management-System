@echo off
setlocal
cd /d "%~dp0"
echo === Configure ===
cmake -S . -B build
if errorlevel 1 goto failed
echo === Build ===
cmake --build build --parallel 2
if errorlevel 1 goto failed
echo === Automated tests ===
ctest --test-dir build --output-on-failure
if errorlevel 1 goto failed
echo.
echo ALL AUTOMATED TESTS PASSED.
pause
exit /b 0
:failed
echo.
echo TEST RUN FAILED. Read the error above and check that CMake and a C++17 compiler are installed.
pause
exit /b 1
