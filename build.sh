#!/bin/sh
# ==== Build the Zakat Calculator on Linux / macOS ====
cd "$(dirname "$0")" || exit 1
echo "Compiling..."
g++ -std=c++17 -O2 -Wall src/main.cpp src/Assets.cpp src/ZakatCalculator.cpp src/FormData.cpp src/HttpServer.cpp \
    -o ZakatCalculator -pthread || { echo "BUILD FAILED"; exit 1; }
echo "BUILD OK. Starting the program..."
./ZakatCalculator
