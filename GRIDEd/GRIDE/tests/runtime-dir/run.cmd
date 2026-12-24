@echo off
rem Black's own planner and the C6747's runtime directory, checked without a window (see runtime-dir.cpp). Needs
rem common\compile built (Release x64). Builds into %TEMP%\gride-black-runtime-dir, with a stand-in
rem lib\tms6747\rts6x.lib beside the program, and runs there with its own APPDATA and USERPROFILE.
setlocal
set ROOT=%~dp0..\..\..\..
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%TEMP%\gride-black-runtime-dir
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if not exist "%T%\lib\tms6747" mkdir "%T%\lib\tms6747"
if not exist "%T%\home\AppData" mkdir "%T%\home\AppData"
cl /nologo /clr /EHa /W0 /MD /I"%~dp0..\..\src" /FU System.dll /FU System.Core.dll /FU System.Xml.dll /FU System.Drawing.dll /FU System.Windows.Forms.dll /FU System.IO.Compression.dll /Fo"%T%\\" /Fe"%T%\runtime-dir.exe" "%~dp0runtime-dir.cpp" "%ROOT%\common\compile\clr\Block.cpp" /link "%BLOCK%\compile.lib" > "%T%\build.log" 2>&1
if errorlevel 1 ( echo runtime-dir: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
echo stand-in for the test > "%T%\lib\tms6747\rts6x.lib"
set APPDATA=%T%\home\AppData
set USERPROFILE=%T%\home
set LOCALAPPDATA=%T%\home\Local
"%T%\runtime-dir.exe"
exit /b %errorlevel%
