cmake_minimum_required(VERSION 3.29)

project(sdl3test
    LANGUAGES CXX)
#
file(GLOB COMPONENT "ccc/*.cxx")
file(GLOB SYSTEM "sss/*.cxx")
file(GLOB ENGINE "engine/*.cxx")
file(GLOB SCENE "scene/*.cxx")

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_ttf REQUIRED CONFIG)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
add_executable(my_app)

target_sources(my_app
    PRIVATE
        FILE_SET modules TYPE CXX_MODULES FILES
      ${SYSTEM} ${COMPONENT} ${ENGINE} ${SCENE}
)

add_compile_options(-lsdl3)

target_link_libraries(my_app PRIVATE SDL3::SDL3 SDL3_image::SDL3_image SDL3_ttf::SDL3_ttf)

target_sources(my_app PRIVATE main.cpp)
