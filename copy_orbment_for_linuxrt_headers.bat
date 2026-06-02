@echo off
setlocal enabledelayedexpansion

:: Set source and target directories
set "SRC_DIR=orbment_for_linuxrt"
set "TARGET_DIR=orbment_for_linuxrt_headers"

echo Preparing directory: %TARGET_DIR%

:: Check if target directory exists
if exist "%TARGET_DIR%" (
    :: If exists, delete all files and subdirectories inside
    del /f /s /q "%TARGET_DIR%\*" >nul 2>&1
    for /d %%d in ("%TARGET_DIR%\*") do rd /s /q "%%d"
) else (
    :: If not exists, create the directory
    mkdir "%TARGET_DIR%"
)

:: Recursively copy all .h and .hpp files
xcopy "%SRC_DIR%\*.h" "%TARGET_DIR%\" /s /y >nul
xcopy "%SRC_DIR%\*.hpp" "%TARGET_DIR%\" /s /y >nul

echo.
echo Done! All header files copied to: %TARGET_DIR%
echo.
pause