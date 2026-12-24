@echo off
rem Black's model of a workspace (Setup 1.10.47), checked without a window (see workspace.cpp). Needs common\compile
rem built (Release x64). Builds into %TEMP%\gride-black-workspace and runs there with its own APPDATA and
rem USERPROFILE; every file it reads it writes itself under that folder's case\. The builds of the example ws-signal
rem (1.10.48: projects of one level together) need the tools beside it: copied from GRIDE_TOOLS, else from the tree's
rem x64\Release (c90, cpp11, masm, link, asm6x, lnk6x, ar6x and the include, lib and share folders).
setlocal
set ROOT=%~dp0..\..\..\..
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%TEMP%\gride-black-workspace
if not defined GRIDE_TOOLS set GRIDE_TOOLS=%ROOT%\x64\Release
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if not exist "%T%\home\AppData" mkdir "%T%\home\AppData"
cl /nologo /clr /EHa /W0 /MD /I"%~dp0..\..\src" /FU System.dll /FU System.Core.dll /FU System.Xml.dll /FU System.Drawing.dll /FU System.Windows.Forms.dll /FU System.IO.Compression.dll /FU System.IO.Compression.FileSystem.dll /Fo"%T%\\" /Fe"%T%\workspace.exe" "%~dp0workspace.cpp" "%~dp0..\..\src\Core\NativeMethods.cpp" "%ROOT%\common\compile\clr\Block.cpp" /link "%BLOCK%\compile.lib" user32.lib gdi32.lib shell32.lib advapi32.lib > "%T%\build.log" 2>&1
if errorlevel 1 ( echo workspace: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
if exist "%GRIDE_TOOLS%\c90.exe" (
    for %%f in (c90 cpp11 masm link asm6x lnk6x ar6x) do copy /y "%GRIDE_TOOLS%\%%f.exe" "%T%" >nul
    for %%d in (include lib share) do if exist "%GRIDE_TOOLS%\%%d" xcopy /e /i /q /y "%GRIDE_TOOLS%\%%d" "%T%\%%d" >nul
) else echo workspace: no tools in %GRIDE_TOOLS% - the builds of ws-signal will fail
set APPDATA=%T%\home\AppData
set USERPROFILE=%T%\home
set LOCALAPPDATA=%T%\home\Local
"%T%\workspace.exe" "%ROOT%\examples\projects\ws-signal"
exit /b %errorlevel%
