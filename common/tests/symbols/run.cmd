@echo off
rem Builds symbols.exe against common\SymbolScan.h and compares what it reads of cases\ with expected.txt, then
rem clr.exe against common\Symbols.h, which checks what the editors ask of it.
rem Run from a Developer Command Prompt for VS (x64), or let this find one.
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "%TEMP%\gride-symbols" mkdir "%TEMP%\gride-symbols"
cl /nologo /EHsc /W4 /WX /O2 /Fe:"%TEMP%\gride-symbols\symbols.exe" /Fo:"%TEMP%\gride-symbols\symbols.obj" symbols.cpp >"%TEMP%\gride-symbols\build.log" 2>&1 || (type "%TEMP%\gride-symbols\build.log" & exit /b 2)
"%TEMP%\gride-symbols\symbols.exe" queries.txt cases\calc.c cases\calc.h cases\shapes.cpp cases\review.c cases\review.cpp cases\refs.c cases\entry.c cases\entry.cpp cases\vectors.asm cases\start.asm cases\masm.asm cases\private.asm cases\macho.s cases\boot.c cases\boot.asm cases\gnu.s >"%TEMP%\gride-symbols\got.txt"
fc /w "%TEMP%\gride-symbols\got.txt" expected.txt >nul || (echo symbols: differs from expected.txt & fc /w "%TEMP%\gride-symbols\got.txt" expected.txt & exit /b 1)
echo symbols: as expected
rem common\Symbols.h as the outlooks use it: C++/CLI, the scanner native inside it, the files read in the background
cl /nologo /clr /EHa /W3 /Fe:"%TEMP%\gride-symbols\clr.exe" /Fo:"%TEMP%\gride-symbols\clr.obj" clr.cpp >"%TEMP%\gride-symbols\clr-build.log" 2>&1 || (type "%TEMP%\gride-symbols\clr-build.log" & exit /b 2)
"%TEMP%\gride-symbols\clr.exe"
