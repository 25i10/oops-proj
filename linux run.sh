#!/bin/bash
set -e

echo "Installing dependencies..."
sudo apt update
sudo apt install -y build-essential git libgl1-mesa-dev libx11-dev libxrandr-dev libxi-dev libxcursor-dev libxinerama-dev libasound2-dev


if [ ! -f "lib/libraylib.a" ]; then
    cd lib

    git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git

    cd raylib/src
    make PLATFORM=PLATFORM_DESKTOP

    cd ../..
    mv raylib/src/libraylib.a .
    rm -rf raylib

    cd ..
fi

if [ ! -f "game" ]; then
g++ src/*.cpp -o game -O1 -Wall -std=c++14 -Wno-missing-braces -L ~/raylib/src -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
fi

./game
