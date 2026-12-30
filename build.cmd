@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
rc /nologo /fo build\Sight.res src\Sight.rc || exit /b 1
set "FLAGS=/nologo /std:c17 /O1 /W4 /WX /MT /GS /guard:cf /DUNICODE /D_UNICODE"
cl %FLAGS% src\sight.c build\Sight.res /Fobuild\Sight.obj /Febuild\Sight.exe /link /SUBSYSTEM:WINDOWS /DYNAMICBASE /NXCOMPAT /HIGHENTROPYVA /GUARD:CF /OPT:REF /OPT:ICF /INCREMENTAL:NO user32.lib gdi32.lib psapi.lib || exit /b 1
cl %FLAGS% tests\geometry.c /Fobuild\geometry.obj /Febuild\geometry.exe || exit /b 1
cl %FLAGS% tests\window.c /Fobuild\window.obj /Febuild\window.exe /link user32.lib gdi32.lib psapi.lib || exit /b 1
build\geometry.exe || exit /b 1
build\window.exe || exit /b 1
echo All tests passed.
