@echo off
setlocal
pushd "%~dp0.."

set "CMAKE=cmake"
where cmake >nul 2>nul
if not errorlevel 1 goto cmake_ok

set "VS_CMAKE=C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if exist "%VS_CMAKE%" (
    set "CMAKE=%VS_CMAKE%"
    goto cmake_ok
)

echo [ERROR] CMake not found.
popd
exit /b 1

:cmake_ok
if not exist "build\CMakeCache.txt" (
    "%CMAKE%" -S . -B build
    if errorlevel 1 (
        popd
        exit /b 1
    )
)

"%CMAKE%" --build build --config Release --target example_auth example_notes
if errorlevel 1 (
    popd
    exit /b 1
)

echo.
echo [OK] Built:
echo   build\Release\example_auth.exe
echo   build\Release\example_notes.exe
popd
