cmake_minimum_required(VERSION 3.20)
project(HomeCinemaCPP)
set(CMAKE_CXX_STANDARD 20)


find_package(Drogon CONFIG REQUIRED)
find_package(botan CONFIG REQUIRED)
find_package(cpp-jwt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)

file(GLOB_RECURSE models CONFIGURE_DEPENDS
     "./models/cpp/*")

file(GLOB_RECURSE controllers CONFIGURE_DEPENDS
     "./controllers/cpp/*")

file(GLOB_RECURSE filters CONFIGURE_DEPENDS
     "./filters/cpp/*")

file(GLOB_RECURSE utilities CONFIGURE_DEPENDS
     "./utilities/cpp/*")

file(COPY "./config.json" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}")
file(COPY "./resources" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}")
file(COPY "./utilities/exe" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}")

add_executable(HomeCinemaCPP main.cpp ${utilities} ${models} ${controllers} ${filters})

target_link_libraries(HomeCinemaCPP PRIVATE Drogon::Drogon Botan::Botan cpp-jwt::cpp-jwt spdlog::spdlog)
