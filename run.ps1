$toolchain = "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
cmake -S . -B build `
  -DCMAKE_TOOLCHAIN_FILE="$toolchain" `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH="C:/Program Files/drogon"  # if you installed Drogon there
cmake --build build --config Release


.\build\Release\HomeCinemaCPP.exe