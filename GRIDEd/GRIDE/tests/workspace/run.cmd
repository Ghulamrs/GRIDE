@echo off
rem Black's model of a workspace (Setup 1.10.47), checked without a window (see workspace.cpp). Needs common\compile
rem built (Release x64). Builds into %TEMP%\gride-black-workspace and runs there with its own APPDATA and
rem USERPROFILE; every file it reads it writes itself under that folder's case\.
setlocal
set ROOT=%~dp0..\..\..\..
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%TEMP%\gride-black-workspace
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if not exist "%T%\home\AppData" mkdir "%T%\home\AppData"
cl /nologo /clr /EHa /W0 /MD /I"%~dp0..\..\src" /FU System.dll /FU System.Core.dll /FU System.Xml.dll /FU System.Drawing.dll /FU System.Windows.Forms.dll /FU System.IO.Compression.dll /FU System.IO.Compression.FileSystem.dll /Fo"%T%\\" /Fe"%T%\workspace.exe" "%~dp0workspace.cpp" "%~dp0..\..\src\Core\NativeMethods.cpp" "%ROOT%\common\compile\clr\Block.cpp" /link "%BLOCK%\compile.lib" user32.lib gdi32.lib shell32.lib advapi32.lib > "%T%\build.log" 2>&1
if errorlevel 1 ( echo workspace: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
set APPDATA=%T%\home\AppData
set USERPROFILE=%T%\home
set LOCALAPPDATA=%T%\home\Local
"%T%\workspace.exe"
exit /b %errorlevel%
