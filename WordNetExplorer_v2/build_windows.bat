@echo off
chcp 65001 >nul
echo ==========================================
echo WordNet Explorer 编译脚本
echo ==========================================

:: 检查 Qt 路径（请修改为你的实际路径）
set QT_PATH=C:\Qt\6.8.0\mingw_64

if not exist "%QT_PATH%" (
    echo [错误] 找不到 Qt 路径: %QT_PATH%
    echo 请编辑此脚本，修改 QT_PATH 为你的 Qt 安装路径
    pause
    exit /b 1
)

echo [1/4] 添加 Qt 到 PATH...
set PATH=%QT_PATH%\bin;%PATH%

echo [2/4] 创建构建目录...
if exist build rmdir /s /q build
mkdir build
cd build

echo [3/4] 运行 CMake...
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="%QT_PATH%"
if errorlevel 1 (
    echo [错误] CMake 配置失败
    pause
    exit /b 1
)

echo [4/4] 编译...
cmake --build . --parallel
if errorlevel 1 (
    echo [错误] 编译失败
    pause
    exit /b 1
)

echo ==========================================
echo 编译成功！
echo 运行: .\WordNetExplorer.exe
echo ==========================================
pause
