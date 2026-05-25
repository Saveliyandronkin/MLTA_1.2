#!/bin/bash

cd "$(dirname "$0")/.."

mkdir -p builds/linux
cd builds/linux

cmake ../.. -DCMAKE_TOOLCHAIN_FILE=../../cmake/linux-toolchain.cmake
make -j$(nproc)

echo "Сборка для Linux завершена"
echo "Исполняемый файл: builds/linux/MLTA_1.2"
