@echo off
setlocal
cd /d "%~dp0"
cmake -S src -B build_ninja -G Ninja -DCMAKE_BUILD_TYPE=Release || exit /b 1
cmake --build build_ninja || exit /b 1
endlocal
