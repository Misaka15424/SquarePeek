@echo off
rem Finds Visual Studio (BuildTools / Community / Professional; C++ and Windows SDK components) via vswhere.
setlocal
rem UTF-8 console output lets CMake record localized /showIncludes prefixes correctly for Ninja.
chcp 65001 >nul
rem Prefer English tools when available.
set "VSLANG=1033"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (echo Visual Studio not found. & exit /b 1)
set "VSDIR="
for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%I"
if not defined VSDIR (echo Visual Studio C++ tools not found. & exit /b 1)
call "%VSDIR%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul
cd /d "%~dp0"
rem A build directory configured with a localized /showIncludes prefix has broken header dependency tracking.
rem Drop only that CMake cache once so the next configure regenerates it with the English prefix.
if exist "build\CMakeFiles\rules.ninja" (
  findstr /L /C:"msvc_deps_prefix = Note: including file:" "build\CMakeFiles\rules.ninja" >nul 2>nul
  if errorlevel 1 (
    if exist "build\CMakeFiles" rmdir /s /q "build\CMakeFiles"
    del /f /q "build\CMakeCache.txt" "build\build.ninja" >nul 2>nul
  )
)
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release >build_configure.log 2>&1 || (type build_configure.log & exit /b 1)
cmake --build build 2>&1
