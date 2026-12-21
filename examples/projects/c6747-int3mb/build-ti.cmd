@echo off
rem build-ti.cmd <cgt-dir> <tag> - int3mb built by one TI C6000 compiler at -O2 and linked with int3mb.cmd
setlocal
cd /d %~dp0
set CG=%~1
set T=%~2
if not exist out mkdir out
"%CG%\bin\cl6x" -mv6740 --abi=eabi -O2 %EXTRA% --symdebug:none -I"%CG%\include" --obj_directory=out\%T% main.c isr.c view.c fnptr.c fdata.c fns_*.c tab_*.c vectors.asm -z -i"%CG%\lib" -lrts6740_elf.lib int3mb.cmd -m out\%T%.map -o out\%T%.out > out\%T%.build.log 2>&1
echo build %T% errorlevel %errorlevel%
