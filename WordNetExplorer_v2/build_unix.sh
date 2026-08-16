#!/bin/bash
set -e

echo "=========================================="
echo "WordNet Explorer 编译脚本"
echo "=========================================="

# 检测系统
if [[ "$OSTYPE" == "darwin"* ]]; then
    # macOS
    QT_PATH="/opt/homebrew/opt/qt@6"
    if [ ! -d "$QT_PATH" ]; then
        QT_PATH="/usr/local/opt/qt@6"
    fi
    export PATH="$QT_PATH/bin:$PATH"
    CMAKE_ARGS="-DCMAKE_PREFIX_PATH=$QT_PATH"
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    # Linux
    CMAKE_ARGS=""
else
    echo "未知系统: $OSTYPE"
    exit 1
fi

echo "[1/4] 创建构建目录..."
rm -rf build
mkdir build
cd build

echo "[2/4] 运行 CMake..."
cmake .. $CMAKE_ARGS

echo "[3/4] 编译..."
cmake --build . --parallel

echo "=========================================="
echo "编译成功！"
echo "运行: ./WordNetExplorer"
echo "=========================================="
