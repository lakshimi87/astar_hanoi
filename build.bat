@echo off
cd /d "%~dp0\cpp"
if not exist build mkdir build
cd build
cmake ..
cmake --build . --config Release
echo Built: cpp\build\Release\hanoi_cli.exe
