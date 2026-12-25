@echo off
setlocal

where gcc >nul 2>&1
if %ERRORLEVEL%==0 (
    echo [Build] Compiling with MinGW gcc...
    gcc -std=c11 -Wall -Wextra -O2 main.c fitness_calc.c data_io.c ui_helper.c -o fittrack.exe -lm
    goto :done
)

where cl >nul 2>&1
if %ERRORLEVEL%==0 (
    echo [Build] Compiling with MSVC cl...
    cl /nologo /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS main.c fitness_calc.c data_io.c ui_helper.c /Fe:fittrack.exe
    goto :done
)

set "VCVARS=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
if exist "%VCVARS%" (
    echo [Build] Initializing Visual Studio environment and compiling with MSVC cl...
    call "%VCVARS%" >nul
    cl /nologo /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS main.c fitness_calc.c data_io.c ui_helper.c /Fe:fittrack.exe
    goto :done
)

echo [Error] Neither gcc nor MSVC cl was found on this machine.
exit /b 1

:done
if %ERRORLEVEL%==0 (
    echo [Success] Built fittrack.exe successfully!
) else (
    echo [Error] Build failed with exit code %ERRORLEVEL%.
)
endlocal
