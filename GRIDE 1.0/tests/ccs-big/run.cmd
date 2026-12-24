@echo off
rem White and a bigger CCS project, and the five samples with no .pro, opened as Open and Import open them - without
rem a window (see ccs-big.cpp). Needs common\compile built (Release x64). Works in %TEMP%\gride-white-ccs-big, with
rem APPDATA and USERPROFILE there: the user's settings.json is not touched, and the installation's - beside the
rem program - is the settings.json GRIDE 1.0 ships.
setlocal
set ROOT=%~dp0..\..\..
set W=%ROOT%\GRIDE 1.0\src
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%TEMP%\gride-white-ccs-big
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if exist "%T%\work\ws" icacls "%T%\work\ws" /remove:d "%USERNAME%" >nul 2>nul
rem a junction is taken away by rmdir as a link, never followed
if exist "%T%" rmdir /s /q "%T%"
mkdir "%T%\obj" "%T%\work" "%T%\home\AppData\Roaming"
xcopy /e /i /q /h "%ROOT%\examples\projects\ccs" "%T%\examples" >nul
rem the C runtime's headers first: White has a process.h of its own
cl /nologo /EHsc /MD /std:c++14 /utf-8 /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /I"%UniversalCRTSdkDir%Include\%UCRTVersion%\ucrt" /I"%W%" /Fo"%T%\obj\\" /Fe"%T%\ccs-big.exe" "%~dp0ccs-big.cpp" "%W%\project.cpp" "%W%\workspace.cpp" "%W%\settings.cpp" "%W%\json.cpp" "%W%\path.cpp" "%W%\options.cpp" "%W%\about.cpp" "%W%\utf8.cpp" "%W%\block.cpp" "%W%\toolchain.cpp" "%W%\process.cpp" "%W%\compile.cpp" "%W%\convert.cpp" "%W%\indent.cpp" "%W%\buffer.cpp" "%W%\syntax.cpp" "%W%\symbols.cpp" "%W%\find.cpp" "%W%\demangle_win.cpp" "%W%\ccs\ccsproject.cpp" "%W%\ccs\ccsoptions.cpp" "%W%\ccs\ccsxml.cpp" "%W%\ccs\ccsworkspace.cpp" "%W%\debugger.cpp" "%W%\shalimar\channel.cpp" "%W%\shalimar\session.cpp" /link "%BLOCK%\compile.lib" > "%T%\build.log" 2>&1
if errorlevel 1 ( echo ccs-big: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
rem the installation's settings.json, as GRIDE 1.0 ships it beside GRIDE.exe: "ccs" on
copy /y "%ROOT%\GRIDE 1.0\settings.json" "%T%" >nul
set APPDATA=%T%\home\AppData\Roaming
set USERPROFILE=%T%\home
set HOME=%T%\home
set HOMEDRIVE=%T:~0,2%
set HOMEPATH=%T:~2%\home
"%T%\ccs-big.exe" "%T%\work" "%T%\examples"
set RESULT=%errorlevel%
if exist "%T%\work\ws" icacls "%T%\work\ws" /remove:d "%USERNAME%" >nul 2>nul
exit /b %RESULT%
