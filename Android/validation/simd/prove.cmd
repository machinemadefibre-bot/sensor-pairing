@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cd /d "%~dp0..\.."
if not exist out\simd mkdir out\simd
set check=cbmc --32 -Iengine -DQUIRC_MAX_REGIONS=2048 -Ivendor -Ivendor/quirc --drop-unused-functions --unwind 6
call :prove bits validation\simd\proof.c ext_proofVector_call_validate_pixelArithmetic_x_x_void_x
if errorlevel 1 exit /b 1
call :prove filter validation\filter-proof.c ext_proofFilter_call_validate_filter_x_x_void_x
exit /b %errorlevel%
:prove
%check% %2 --function %3 --cover location > "out\simd\%1-reach.txt"
if errorlevel 1 exit /b 1
%check% %2 --function %3 --unwinding-assertions --bounds-check --pointer-check --pointer-overflow-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --slice-formula --trace > "out\simd\%1-proof.txt"
exit /b %errorlevel%
