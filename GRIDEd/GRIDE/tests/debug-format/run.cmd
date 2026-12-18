@echo off
rem Builds debug-format.exe against src\Services\DebugFormat.h and Grey's copy, and runs its cases (WP2.8).
rem Run from a Developer Command Prompt for VS (x64), or let this find one.
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "%TEMP%\gride-debug-format" mkdir "%TEMP%\gride-debug-format"
cl /nologo /clr /EHa /W3 /I ..\..\src /Fe:"%TEMP%\gride-debug-format\debug-format.exe" /Fo:"%TEMP%\gride-debug-format\debug-format.obj" debug-format.cpp >"%TEMP%\gride-debug-format\build.log" 2>&1 || (type "%TEMP%\gride-debug-format\build.log" & exit /b 2)
"%TEMP%\gride-debug-format\debug-format.exe" "%~dp0."
