@echo off
rem White's changes to a CCS project, checked without a window (see ccs-edits.cpp). Needs common\compile built
rem (Release x64). Works in %TEMP%\gride-white-ccs-edits; the user's settings.json is not touched. GRIDE's changes go
rem to the copy's .gride\edits.json; the check makes that folder unwritable for a while (icacls), taken away here too.
setlocal
set ROOT=%~dp0..\..\..
set W=%ROOT%\GRIDE 1.0\src
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%TEMP%\gride-white-ccs-edits
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if exist "%T%\proj\Hello\.gride" icacls "%T%\proj\Hello\.gride" /remove:d "%USERNAME%" /t >nul 2>nul
if exist "%T%" ( attrib -r "%T%\home\AppData\Roaming\GRIDE\settings.json" >nul 2>nul & rmdir /s /q "%T%" )
mkdir "%T%\obj" "%T%\home\AppData\Roaming\GRIDE" "%T%\proj\shared"
xcopy /e /i /q /h "%ROOT%\examples\projects\ccs\Hello" "%T%\proj\Hello" >nul
echo int added(void) { return 1; }> "%T%\proj\shared\added.c"
echo { "ccs": { "enabled": true } }> "%T%\home\AppData\Roaming\GRIDE\settings.json"
rem the C runtime's headers first: White has a process.h of its own
cl /nologo /EHsc /MD /std:c++14 /D_CRT_SECURE_NO_WARNINGS /I"%UniversalCRTSdkDir%Include\%UCRTVersion%\ucrt" /I"%W%" /Fo"%T%\obj\\" /Fe"%T%\ccs-edits.exe" "%~dp0ccs-edits.cpp" "%W%\project.cpp" "%W%\workspace.cpp" "%W%\settings.cpp" "%W%\json.cpp" "%W%\path.cpp" "%W%\options.cpp" "%W%\about.cpp" "%W%\utf8.cpp" "%W%\block.cpp" "%W%\toolchain.cpp" "%W%\process.cpp" "%W%\compile.cpp" "%W%\convert.cpp" "%W%\indent.cpp" "%W%\buffer.cpp" "%W%\syntax.cpp" "%W%\symbols.cpp" "%W%\find.cpp" "%W%\demangle_win.cpp" "%W%\ccs\ccsproject.cpp" "%W%\ccs\ccsoptions.cpp" "%W%\ccs\ccsxml.cpp" "%W%\ccs\ccsworkspace.cpp" "%W%\debugger.cpp" "%W%\shalimar\channel.cpp" "%W%\shalimar\session.cpp" /link "%BLOCK%\compile.lib" > "%T%\build.log" 2>&1
if errorlevel 1 ( echo ccs-edits: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
rem the Compiler Options' table (compile 1.18)
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
rem and the compatibility rules the block reads from beside it, as an installation has them (compile 1.20)
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
set APPDATA=%T%\home\AppData\Roaming
set USERPROFILE=%T%\home
set HOME=%T%\home
set HOMEDRIVE=%T:~0,2%
set HOMEPATH=%T:~2%\home
"%T%\ccs-edits.exe" "%T%\proj\Hello" "%T%\home\AppData\Roaming\GRIDE\settings.json"
set RESULT=%errorlevel%
if exist "%T%\proj\Hello\.gride" icacls "%T%\proj\Hello\.gride" /remove:d "%USERNAME%" /t >nul 2>nul
rem A CCS project's build and its console (Setup 1.10.50): the same program in %T%\bin with GRIDE's tools beside it - the
rem full build's x64\Release, or the folder GRIDE_TOOLS names - and the settings.json GRIDE 1.0 ships; skipped, and said,
rem where the tools are not built. A copy of Hello (made c-bank, two files) is built for Windows and the C6747, and copies
rem of MathLib (a library), Timer (its own vectors.asm) and Sample (C++) for the C6747.
set TOOLS=%GRIDE_TOOLS%
if "%TOOLS%"=="" set TOOLS=%ROOT%\x64\Release
if not exist "%TOOLS%\c90.exe" ( echo ccs-edits: the builds are not checked - GRIDE's tools are not built: %TOOLS%\c90.exe & exit /b %RESULT% )
mkdir "%T%\bin" "%T%\builds"
copy /y "%T%\ccs-edits.exe" "%T%\bin" >nul
copy /y "%BLOCK%\compile.dll" "%T%\bin" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%\bin" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%\bin" >nul
copy /y "%ROOT%\GRIDE 1.0\settings.json" "%T%\bin" >nul
copy /y "%TOOLS%\*.exe" "%T%\bin" >nul
xcopy /e /i /q "%TOOLS%\include" "%T%\bin\include" >nul
xcopy /e /i /q "%TOOLS%\lib" "%T%\bin\lib" >nul
xcopy /e /i /q /h "%ROOT%\examples\projects\ccs\Hello" "%T%\builds\c-bank" >nul
xcopy /e /i /q /h "%ROOT%\examples\projects\ccs\MathLib" "%T%\builds\MathLib" >nul
xcopy /e /i /q /h "%ROOT%\examples\projects\ccs\Timer" "%T%\builds\Timer" >nul
xcopy /e /i /q /h "%ROOT%\examples\projects\ccs\Sample" "%T%\builds\Sample" >nul
"%T%\bin\ccs-edits.exe" --builds "%T%\builds"
if errorlevel 1 set RESULT=1
exit /b %RESULT%
