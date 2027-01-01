@echo off
rem One-click local build + NSIS package + machine-wide install.
rem Double-click, or run: package-install-local.cmd -NoPause
rem Options: -NoInstall (build + package only), -Installer (install via generated setup)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0package-install-local.ps1" %*
exit /b %ERRORLEVEL%
