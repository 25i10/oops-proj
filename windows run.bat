if not exist "lib/libraylib.a" (
cd lib
git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git

cd raylib/src
mingw32-make PLATFORM=PLATFORM_DESKTOP
cd ../..
move "raylib\src\libraylib.a" "."
rmdir /s /q raylib
cd ..
)

if not exist "game.exe" g++ src/*.cpp -o game.exe -O1 -Wall -std=c++14 -Wno-missing-braces -I include/ -L lib/ -lraylib -lopengl32 -lgdi32 -lwinmm
game.exe