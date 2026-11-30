@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0"
echo =======================================================
echo   RESTAURANTFLOW - C++ / Qt Windows Release Builder
 echo =======================================================
if "%QTDIR%"=="" (
  echo ERROR: QTDIR not set. Example:
  echo   set "QTDIR=C:\Qt\6.8.3\mingw_64"
  echo Use the actual path of your installed Qt kit.
  echo Read README.md for Qt Creator setup.
  pause
  exit /b 1
)
if not exist "%QTDIR%\bin\windeployqt.exe" (
  echo ERROR: windeployqt.exe not found inside QTDIR.
  pause
  exit /b 1
)
where cmake >nul 2>&1
if errorlevel 1 (
  echo ERROR: CMake not on PATH. Open Qt terminal or install CMake.
  pause
  exit /b 1
)
echo Configuring...
cmake -S . -B build -DCMAKE_PREFIX_PATH="%QTDIR%" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
if errorlevel 1 goto fail
echo Building...
cmake --build build --config Release --parallel 4
if errorlevel 1 goto fail
if not exist dist mkdir dist
if exist "build\Release\RestaurantFlow.exe" (
  copy /Y "build\Release\RestaurantFlow.exe" "dist\RestaurantFlow.exe" >nul
) else if exist "build\RestaurantFlow.exe" (
  copy /Y "build\RestaurantFlow.exe" "dist\RestaurantFlow.exe" >nul
) else (
  echo ERROR: Executable missing. Verify compiler matches your Qt kit.
  goto fail
)
echo Deploying required Qt libraries...
"%QTDIR%\bin\windeployqt.exe" --release --no-translations "dist\RestaurantFlow.exe"
if errorlevel 1 goto fail
echo.
echo SUCCESS: dist\RestaurantFlow.exe
explorer dist
pause
exit /b 0
:fail
echo BUILD FAILED: Install a matching C++ compiler and Qt kit.
pause
exit /b 1
