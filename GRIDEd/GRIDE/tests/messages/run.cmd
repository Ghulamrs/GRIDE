@echo off
rem Builds messages.exe against src\Services\BuildMessage.h and compares what it reads with expected.txt.
rem Run from a Developer Command Prompt for VS (x64), or let this find one.
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "%TEMP%\gride-messages" mkdir "%TEMP%\gride-messages"
cl /nologo /clr /EHa /W0 /I ..\..\src /FU System.dll /FU System.Core.dll /Fe:"%TEMP%\gride-messages\messages.exe" /Fo:"%TEMP%\gride-messages\messages.obj" messages.cpp >"%TEMP%\gride-messages\build.log" 2>&1 || (type "%TEMP%\gride-messages\build.log" & exit /b 2)
"%TEMP%\gride-messages\messages.exe" cases.txt >"%TEMP%\gride-messages\got.txt"
fc /w "%TEMP%\gride-messages\got.txt" expected.txt >nul && (echo messages: as expected & exit /b 0)
echo messages: differs from expected.txt
fc /w "%TEMP%\gride-messages\got.txt" expected.txt
exit /b 1
