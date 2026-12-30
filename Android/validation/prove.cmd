@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0.."
if not exist out mkdir out
cbmc engine\binding.c validation\proof.c --function ext_proofPairing_call_validate_binding_x_x_void_x --unwind 2 --cover location > out\reach.txt
if errorlevel 1 exit /b 1
cbmc engine\binding.c validation\proof.c --function ext_proofPairing_call_validate_binding_x_x_void_x --unwind 2 --unwinding-assertions --bounds-check --pointer-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --slice-formula --trace > out\proof.txt
exit /b %errorlevel%

