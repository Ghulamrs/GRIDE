@echo off
rem White builds and runs a project under a folder named in Urdu - and from an installation under one - without a
rem window (see unicode-build.cpp). Needs common\compile built (Release x64) and GRIDE's tools: the full build's
rem x64\Release (c90, masm, link, asm6x, lnk6x, sim6747, vm6747 ... and its include and lib), or the folder
rem GRIDE_TOOLS names. Works in %TEMP%\gride-white-unicode-build, with APPDATA and USERPROFILE there: the user's
rem settings.json is not touched, and the installation's - beside the program - is the settings.json GRIDE 1.0 ships.
setlocal
set ROOT=%~dp0..\..\..
set W=%ROOT%\GRIDE 1.0\src
set BLOCK=%ROOT%\common\compile\x64\Release
set TOOLS=%GRIDE_TOOLS%
if "%TOOLS%"=="" set TOOLS=%ROOT%\x64\Release
set T=%TEMP%\gride-white-unicode-build
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
if not exist "%TOOLS%\c90.exe" ( echo GRIDE's tools are not built: %TOOLS%\c90.exe - build them, or name them in GRIDE_TOOLS & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if exist "%T%" rmdir /s /q "%T%"
mkdir "%T%\bin\obj" "%T%\work" "%T%\home\AppData\Roaming"
rem the C runtime's headers first: White has a process.h of its own
cl /nologo /EHsc /MD /std:c++14 /utf-8 /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /I"%UniversalCRTSdkDir%Include\%UCRTVersion%\ucrt" /I"%W%" /Fo"%T%\bin\obj\\" /Fe"%T%\bin\unicode-build.exe" "%~dp0unicode-build.cpp" "%W%\project.cpp" "%W%\workspace.cpp" "%W%\settings.cpp" "%W%\json.cpp" "%W%\path.cpp" "%W%\options.cpp" "%W%\about.cpp" "%W%\utf8.cpp" "%W%\block.cpp" "%W%\toolchain.cpp" "%W%\process.cpp" "%W%\compile.cpp" "%W%\convert.cpp" "%W%\indent.cpp" "%W%\buffer.cpp" "%W%\syntax.cpp" "%W%\symbols.cpp" "%W%\find.cpp" "%W%\demangle_win.cpp" "%W%\ccs\ccsproject.cpp" "%W%\ccs\ccsoptions.cpp" "%W%\ccs\ccsxml.cpp" "%W%\ccs\ccsworkspace.cpp" "%W%\debugger.cpp" "%W%\shalimar\channel.cpp" "%W%\shalimar\session.cpp" /link "%BLOCK%\compile.lib" > "%T%\build.log" 2>&1
if errorlevel 1 ( echo unicode-build: does not build - see %T%\build.log & exit /b 2 )
rmdir /s /q "%T%\bin\obj"
rem the installation: compile.dll and what it reads, the settings.json GRIDE 1.0 ships, and the tools with their
rem headers and libraries - all beside the program, as GRIDE.exe has them
copy /y "%BLOCK%\compile.dll" "%T%\bin" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%\bin" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%\bin" >nul
copy /y "%ROOT%\GRIDE 1.0\settings.json" "%T%\bin" >nul
copy /y "%TOOLS%\*.exe" "%T%\bin" >nul
xcopy /e /i /q "%TOOLS%\include" "%T%\bin\include" >nul
xcopy /e /i /q "%TOOLS%\lib" "%T%\bin\lib" >nul
set APPDATA=%T%\home\AppData\Roaming
set USERPROFILE=%T%\home
set HOME=%T%\home
set HOMEDRIVE=%T:~0,2%
set HOMEPATH=%T:~2%\home
"%T%\bin\unicode-build.exe" "%T%\work" %1
exit /b %errorlevel%
