@echo off
setlocal

set "SRC=%~dp0"
set "OUT=%TEMP%\exam_zoroirchev_build"
set "PATH=C:\msys64\mingw64\bin;%PATH%"

if not exist "C:\msys64\mingw64\bin\g++.exe" (
    echo MSYS2 MinGW64 not found. Install MSYS2 and packages first.
    exit /b 1
)

powershell -NoProfile -Command "$src='%SRC%'; New-Item -ItemType Directory -Path '%OUT%' -Force | Out-Null; Copy-Item -LiteralPath (Join-Path $src 'CMakeLists.txt') -Destination '%OUT%' -Force; Copy-Item -LiteralPath (Join-Path $src '2') -Destination '%OUT%' -Recurse -Force"
if errorlevel 1 exit /b 1

pushd "%OUT%"
cmake -B build -S . -G Ninja -DCMAKE_BUILD_TYPE=Release ^
  -DCMAKE_PREFIX_PATH=C:/msys64/mingw64 ^
  -DSFML_DIR=C:/msys64/mingw64/lib/cmake/SFML
if errorlevel 1 popd & exit /b 1
cmake --build build
set "ERR=%ERRORLEVEL%"
popd

copy /Y "%OUT%\build\2\task2_analog_clock.exe" "%SRC%2\" >nul
powershell -NoProfile -Command "$m='C:\msys64\mingw64\bin'; $dst='%SRC%2'; $dlls=@('libgcc_s_seh-1.dll','libstdc++-6.dll','libsfml-window-3.dll','libsfml-system-3.dll','libwinpthread-1.dll'); foreach($x in $dlls){ $p=Join-Path $m $x; if(Test-Path $p){ Copy-Item $p $dst -Force } }"

if "%ERR%" neq "0" exit /b %ERR%
echo OK: exe created in folder "2"
endlocal
