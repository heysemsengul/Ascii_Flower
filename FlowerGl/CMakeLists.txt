cmake_minimum_required(VERSION 3.20)
project(FlowerGL C)
set(CMAKE_C_STANDARD 11)

include(FetchContent)
FetchContent_Declare(raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(raylib)

add_executable(FlowerGL main.c)
target_link_libraries(FlowerGL raylib)