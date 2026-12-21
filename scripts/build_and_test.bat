@echo off
setlocal
pushd "%~dp0.." || exit /b 1
if not exist CMakeLists.txt (
  echo Missing CMakeLists.txt. Place this file in ADS\scripts.
  goto :fail
)
where cmake.exe >nul 2>&1 && goto :build
for %%E in (Community Professional Enterprise BuildTools) do (
  if exist "%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat" (
    call "%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat" -no_logo
    if errorlevel 1 goto :fail
    goto :build
  )
)
echo CMake not found. Try the VS 2022 Developer Command Prompt.
goto :fail
:build
cmake -S . -B build -G "Visual Studio 17 2022"
if errorlevel 1 goto :fail
cmake --build build --config Debug
if errorlevel 1 goto :fail
ctest --test-dir build -C Debug --output-on-failure
if errorlevel 1 goto :fail
echo Build and tests passed.
set "rc=0"
goto :end
:fail
echo Build or tests did not complete successfully.
set "rc=1"
:end
popd
pause
exit /b %rc%
