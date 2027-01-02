@echo off
rem White keeps a project's "toolchain": "sx" (see sx-word.cpp). Needs common\compile built (Release x64). Works in
rem %TEMP%\gride-white-sx-word, with APPDATA and USERPROFILE there: the user's settings.json is not touched.
setlocal
set ROOT=%~dp0..\..\..
set W=%ROOT%\GRIDE 1.0\src
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%TEMP%\gride-white-sx-word
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if exist "%T%" rmdir /s /q "%T%"
mkdir "%T%\obj" "%T%\work" "%T%\home\AppData\Roaming"
cl /nologo /EHsc /MD /std:c++14 /utf-8 /D_CRT_SECURE_NO_WARNINGS /DNOMINMAX /I"%UniversalCRTSdkDir%Include\%UCRTVersion%\ucrt" /I"%W%" /Fo"%T%\obj\\" /Fe"%T%\sx-word.exe" "%~dp0sx-word.cpp" "%W%\project.cpp" "%W%\workspace.cpp" "%W%\settings.cpp" "%W%\json.cpp" "%W%\path.cpp" "%W%\options.cpp" "%W%\about.cpp" "%W%\utf8.cpp" "%W%\block.cpp" "%W%\toolchain.cpp" "%W%\process.cpp" "%W%\compile.cpp" "%W%\convert.cpp" "%W%\indent.cpp" "%W%\buffer.cpp" "%W%\syntax.cpp" "%W%\symbols.cpp" "%W%\find.cpp" "%W%\demangle_win.cpp" "%W%\ccs\ccsproject.cpp" "%W%\ccs\ccsoptions.cpp" "%W%\ccs\ccsxml.cpp" "%W%\ccs\ccsworkspace.cpp" "%W%\debugger.cpp" "%W%\shalimar\channel.cpp" "%W%\shalimar\session.cpp" /link "%BLOCK%\compile.lib" > "%T%\build.log" 2>&1
if errorlevel 1 ( echo sx-word: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
set APPDATA=%T%\home\AppData\Roaming
set USERPROFILE=%T%\home
"%T%\sx-word.exe" "%T%\work"
exit /b %errorlevel%
