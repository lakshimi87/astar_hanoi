@echo off
if "%1"=="python" (
    shift
    python "%~dp0python\hanoi_solver.py" %2 %3 %4 %5 %6
) else (
    "%~dp0cpp\build\Release\hanoi_cli.exe" %*
)
