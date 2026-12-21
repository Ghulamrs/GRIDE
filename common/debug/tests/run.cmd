@echo off
rem Builds expr-tests.exe from ..\Expr.cpp, the debuggers' C expression evaluator (WP3.3), and runs its cases.
rem Run from a Developer Command Prompt for VS (x64), or let this find one. Its files go to %TEMP%\gride-expr-tests.
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "%TEMP%\gride-expr-tests" mkdir "%TEMP%\gride-expr-tests"
cl /nologo /EHsc /W4 /WX /std:c++17 /Fe:"%TEMP%\gride-expr-tests\expr-tests.exe" /Fo:"%TEMP%\gride-expr-tests\\" expr-tests.cpp ..\Expr.cpp >"%TEMP%\gride-expr-tests\build.log" 2>&1 || (type "%TEMP%\gride-expr-tests\build.log" & exit /b 2)
"%TEMP%\gride-expr-tests\expr-tests.exe"
