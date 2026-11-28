@echo off
rem Double-click to install Alien: Isolation co-op. Close the game first.
cd /d "%~dp0"
echo Alien: Isolation co-op - install
echo.
echo Character bodies put your partner in the game as a story character (Taylor, Samuels...) in every level.
echo They need the .NET 8 runtime and take a few minutes. You can add them later by running this again.
echo.
set /p BODIES=Install character bodies too? [Y/N] 
if /i "%BODIES%"=="Y" (
  powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1" -Skins
) else (
  powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1"
)
echo.
pause
