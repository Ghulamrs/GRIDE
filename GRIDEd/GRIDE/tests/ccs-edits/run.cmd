@echo off
rem Black's changes to a CCS project, checked without a window (see ccs-edits.cpp). Needs common\compile built
rem (Release x64). Builds into %TEMP%\gride-black-ccs-edits; reads case\t.pjt and writes nothing beside it.
setlocal
set ROOT=%~dp0..\..\..\..
set BLOCK=%ROOT%\common\compile\x64\Release
set T=%TEMP%\gride-black-ccs-edits
if not exist "%BLOCK%\compile.lib" ( echo common\compile is not built: %BLOCK%\compile.lib & exit /b 2 )
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
if not exist "%T%" mkdir "%T%"
cl /nologo /clr /EHa /W0 /MD /I"%~dp0..\..\src" /FU System.dll /FU System.Core.dll /FU System.Xml.dll /FU System.Drawing.dll /FU System.Windows.Forms.dll /FU System.IO.Compression.dll /Fo"%T%\\" /Fe"%T%\ccs-edits.exe" "%~dp0ccs-edits.cpp" "%ROOT%\common\compile\clr\Block.cpp" /link "%BLOCK%\compile.lib" > "%T%\build.log" 2>&1
if errorlevel 1 ( echo ccs-edits: does not build - see %T%\build.log & exit /b 2 )
copy /y "%BLOCK%\compile.dll" "%T%" >nul
rem the two definition files beside it, as an installation has them: without them every plan of the block warns that
rem its built-in copy is in use (compile 1.20)
copy /y "%ROOT%\common\toolchain.json" "%T%" >nul
copy /y "%ROOT%\common\compatibility.json" "%T%" >nul
"%T%\ccs-edits.exe" "%~dp0case\t.pjt"
exit /b %errorlevel%
