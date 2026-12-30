@echo off
rem Grey's own planner's screen in compile.dll's form (Setup 1.10.50), checked without a window (see own-planner.cpp).
rem Needs common\compile built (Release x64). Builds into %1 (else %TEMP%\gride-grey-own-planner) and runs there with
rem its own APPDATA, USERPROFILE and TEMP; the examples it builds are copied under that folder's case\ first. The builds
rem need the tools beside it: copied from GRIDE_TOOLS, else from GRIDE 2.0's x64\Release (c90, cpp11, masm, link,
rem asm6x, lnk6x, ar6x and the include, lib and share folders).
setlocal
set ROOT=%~dp0..\..\..
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%~1
if "%T%"=="" set T=%TEMP%\gride-grey-own-planner
if not defined GRIDE_TOOLS set GRIDE_TOOLS=%ROOT%\GRIDE 2.0\x64\Release
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if not exist "%T%\home\AppData" mkdir "%T%\home\AppData"
if not exist "%T%\temp" mkdir "%T%\temp"
cl /nologo /clr /EHa /W0 /MD /utf-8 /I"%~dp0..\..\src" /FU System.dll /FU System.Core.dll /FU System.Xml.dll /FU System.Drawing.dll /FU System.Windows.Forms.dll /FU System.Runtime.Serialization.dll /FU System.IO.Compression.dll /FU System.IO.Compression.FileSystem.dll /Fo"%T%\\" /Fe"%T%\own-planner.exe" "%~dp0own-planner.cpp" "%ROOT%\common\compile\clr\Block.cpp" /link "%BLOCK%\compile.lib" user32.lib gdi32.lib shell32.lib advapi32.lib > "%T%\build.log" 2>&1
if errorlevel 1 ( echo own-planner: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
if exist "%GRIDE_TOOLS%\c90.exe" (
    for %%f in (c90 cpp11 masm link asm6x lnk6x ar6x) do copy /y "%GRIDE_TOOLS%\%%f.exe" "%T%" >nul
    for %%d in (include lib share) do if exist "%GRIDE_TOOLS%\%%d" xcopy /e /i /q /y "%GRIDE_TOOLS%\%%d" "%T%\%%d" >nul
) else echo own-planner: no tools in %GRIDE_TOOLS% - the builds will fail
set APPDATA=%T%\home\AppData
set USERPROFILE=%T%\home
set LOCALAPPDATA=%T%\home\Local
set TEMP=%T%\temp
set TMP=%T%\temp
"%T%\own-planner.exe" "%ROOT%\examples\projects"
exit /b %errorlevel%
