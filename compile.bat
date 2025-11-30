@echo off

REM 尝试使用Visual C++编译器
if exist "%VS140COMNTOOLS%\" (
    call "%VS140COMNTOOLS%\VsDevCmd.bat"
    goto compile_with_cl
)

REM 尝试使用Visual Studio 2019/2022
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2019\Community\Common7\Tools\" (
    call "%ProgramFiles(x86)%\Microsoft Visual Studio\2019\Community\Common7\Tools\VsDevCmd.bat"
    goto compile_with_cl
)

REM 尝试使用g++
g++ --version >nul 2>nul
if %errorlevel% equ 0 goto compile_with_gcc

echo 未找到可用的C++编译器！
echo 请确保已安装Visual Studio或MinGW，并将编译器添加到系统路径中。
pause
exit /b 1

:compile_with_cl
mkdir bin 2>nul
cl /std:c++17 /EHsc /nologo /Fe:bin\tree-scope.exe src\*.cpp /I src
goto end

:compile_with_gcc
mkdir bin 2>nul
g++ -std=c++17 -o bin\tree-scope.exe src\*.cpp -I src
goto end

:end
if %errorlevel% equ 0 echo 编译成功！可执行文件位于 bin\tree-scope.exe
pause
