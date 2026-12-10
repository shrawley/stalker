@echo off
rem MS-DOS build with Borland Turbo C++ 3.01 (TCC.EXE must be on PATH).
rem For Linux, use the Makefile instead.
rem Compiles inside src\ so TCC sees sources, headers and .OBJ files
rem in the current directory, then copies STALKER.EXE up here.
rem   -ml  large memory model
rem   -e   output executable name

cd src
tcc -ml -estalker.exe stalker.c proc.c str.c > errors.txt
if errorlevel 1 goto failed
copy stalker.exe .. >nul
del stalker.exe
del *.obj
cd ..
echo Build OK: STALKER.EXE
goto end

:failed
cd ..
echo Build FAILED.

:end
