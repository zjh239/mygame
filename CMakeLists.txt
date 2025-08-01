cmake_minimum_required(VERSION 3.29)

project(sdl3test
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fdiagnostics-color=always")

#
file(GLOB SRC
     "src/*.cxx"
)

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_ttf REQUIRED CONFIG)

add_executable(my_app)

target_sources(my_app
    PRIVATE
        FILE_SET modules TYPE CXX_MODULES FILES
            ${SRC}
)

add_compile_options(-lsdl3)

target_link_libraries(my_app PRIVATE SDL3::SDL3 SDL3_image::SDL3_image SDL3_ttf::SDL3_ttf)
target_sources(my_app PRIVATE src/main.cpp)
