@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0.."
if not exist out mkdir out
set check=cbmc --32 -DQUIRC_MAX_REGIONS=2048 -Ivendor -Ivendor/quirc validation\filter-proof.c --function ext_proofFilter_call_validate_filter_x_x_void_x --drop-unused-functions --unwind 6
%check% --cover location > out\filter-reach.txt
if errorlevel 1 exit /b 1
%check% --unwinding-assertions --bounds-check --pointer-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --slice-formula --trace > out\filter-proof.txt
exit /b %errorlevel%
