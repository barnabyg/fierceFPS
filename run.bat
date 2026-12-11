@echo off
setlocal
set "game=%~dp0Saved\Package\Windows\HollowVault.exe"
if exist "%game%" (
    start "" "%game%"
) else (
    pwsh -NoProfile -File "%~dp0Scripts\Game.ps1" Play
)
if errorlevel 1 (
    echo Could not start The Hollow Vault. See the message above.
    pause
    exit /b 1
)
