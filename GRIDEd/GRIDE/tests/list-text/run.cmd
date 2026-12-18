@echo off
rem Builds list-text.exe against src\UI\Panes\ListText.h and Grey's copy, and runs its cases (WP2.10).
rem Run from a Developer Command Prompt for VS (x64), or let this find one.
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "%TEMP%\gride-list-text" mkdir "%TEMP%\gride-list-text"
cl /nologo /clr /EHa /W3 /I ..\..\src /Fe:"%TEMP%\gride-list-text\list-text.exe" /Fo:"%TEMP%\gride-list-text\list-text.obj" list-text.cpp >"%TEMP%\gride-list-text\build.log" 2>&1 || (type "%TEMP%\gride-list-text\build.log" & exit /b 2)
"%TEMP%\gride-list-text\list-text.exe"
