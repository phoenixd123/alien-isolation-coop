@echo off
rem Double-click to uninstall Alien: Isolation co-op. Close the game first. Your co-op saves are kept.
cd /d "%~dp0"
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1" -Uninstall
echo.
pause
