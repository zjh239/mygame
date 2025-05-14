cmake_minimum_required(VERSION 3.29)

project(sdl3test
    # VERSION 0.3
    # DESCRIPTION "Polikit: Polyhedral analyzing toolkits."
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_SCAN_FOR_MODULES ON)

#
file(GLOB SRC
     "*.cxx"
)

find_package(SDL3 REQUIRED CONFIG)
# target_link_libraries(my_app PRIVATE SDL3::SDL3)

add_executable(my_app)

# first compile the modules
target_sources(my_app
    PRIVATE
        FILE_SET modules TYPE CXX_MODULES FILES
            ${SRC}
)

add_compile_options(-lsdl3)
# then compile the excutable file
target_link_libraries(my_app PRIVATE SDL3::SDL3)
target_sources(my_app PRIVATE main.cpp)
