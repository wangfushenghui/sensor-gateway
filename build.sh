#!/bin/bash
set -e
cd "$(dirname "$0")"
BUILD=build

# 0. 清理旧构建
rm -rf "$BUILD"
mkdir "$BUILD"

# 1. 配置（把 Makefile 里的 CROSS_COMPILE 环境变量原样透传）
cmake -B "$BUILD" \
      -DCMAKE_BUILD_TYPE=Release \
      -DCROSS_COMPILE="${CROSS_COMPILE}"

# 2. 编译
cmake --build "$BUILD" -- -j$(nproc)

# 3. （可选）直接装到系统
# cmake --install "$BUILD"