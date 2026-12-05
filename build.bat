@echo off
setlocal EnableExtensions
set "PATH=C:\msys64\ucrt64\bin;%PATH%"

rem HexoDash 1.0.0 - x64 release build
rem Run from an MSYS2 UCRT64 environment (current recommended GCC toolchain).

where gcc >nul 2>nul
if errorlevel 1 (
    echo [ERROR] gcc was not found in PATH.
    echo Install the MSYS2 MinGW-w64 x86_64 GCC toolchain first.
    exit /b 1
)
where windres >nul 2>nul
if errorlevel 1 (
    echo [ERROR] windres was not found in PATH.
    exit /b 1
)

if not exist build mkdir build
if not exist dist mkdir dist

echo [1/2] Compiling Windows resources...
windres --codepage=65001 -i HexoDash.rc -O coff -o build\HexoDash-res.o
if errorlevel 1 (
    echo [ERROR] Resource compilation failed.
    exit /b 1
)

echo [2/2] Compiling HexoDash.exe...
gcc -std=c17 -finput-charset=UTF-8 -O3 -flto -fuse-linker-plugin -fno-fat-lto-objects ^
  -march=x86-64 -mtune=generic ^
  -fomit-frame-pointer -ffunction-sections -fdata-sections ^
  -fstack-protector-strong -fno-ident -DNDEBUG ^
  -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -D_WIN32_IE=0x0600 ^
  -Wall -Wextra -Wpedantic ^
  -municode -mwindows ^
  -Wl,--gc-sections -Wl,--strip-all -Wl,--dynamicbase -Wl,--nxcompat ^
  -Wl,--high-entropy-va -Wl,--no-insert-timestamp ^
  -static -static-libgcc ^
  -o dist\HexoDash.exe src\HexoDash.c build\HexoDash-res.o ^
  -lcomctl32 -luser32 -lgdi32
if errorlevel 1 (
    echo [ERROR] C compilation or linking failed.
    exit /b 1
)

echo.
echo [OK] Built: dist\HexoDash.exe
for %%F in (dist\HexoDash.exe) do echo [SIZE] %%~zF bytes
exit /b 0
