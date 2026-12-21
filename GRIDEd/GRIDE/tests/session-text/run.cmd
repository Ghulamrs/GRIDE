@echo off
rem Builds session-text.exe against src\Services\SessionText.h and Grey's copy, and runs its cases (WP3.2).
rem Run from a Developer Command Prompt for VS (x64), or let this find one.
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "%TEMP%\gride-session-text" mkdir "%TEMP%\gride-session-text"
cl /nologo /clr /EHa /W3 /I ..\..\src /Fe:"%TEMP%\gride-session-text\session-text.exe" /Fo:"%TEMP%\gride-session-text\session-text.obj" session-text.cpp >"%TEMP%\gride-session-text\build.log" 2>&1 || (type "%TEMP%\gride-session-text\build.log" & exit /b 2)
"%TEMP%\gride-session-text\session-text.exe"
