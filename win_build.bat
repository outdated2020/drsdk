cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:\Qt\6.2.4\msvc2019_64 -S ./
cmake --build build --config Release
cmake --install build --config Release

cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:\Qt\6.2.4\msvc2019_64 -S ./
cmake --build build --config Debug
cmake --install build --config Debug