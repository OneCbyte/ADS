@echo off
setlocal
pushd "%~dp0" || exit /b 1
where cmake >nul 2>&1 && goto :build
for %%E in (Community Professional Enterprise BuildTools) do (
  if exist "%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat" (
    set "devcmd=%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat"
    goto :loadvs
  )
)
goto :missing
:loadvs
call "%devcmd%" -no_logo
if errorlevel 1 goto :failed
:build
cmake -S . -B build -G "Visual Studio 17 2022"
if errorlevel 1 goto :failed
cmake --build build --config Debug
if errorlevel 1 goto :failed
ctest --test-dir build -C Debug --output-on-failure
if errorlevel 1 goto :failed
echo Build and tests passed.
set "result=0"
goto :finish
:missing
echo CMake not found. Run from the VS 2022 Developer Command Prompt.
:failed
echo Build or tests failed. See the message above.
set "result=1"
:finish
popd
pause
exit /b %result%
