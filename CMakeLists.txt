cmake_minimum_required(VERSION 3.16)
project(v60 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(v60_lib
    src/EquipamentoCafe.cpp
    src/MoedorManual.cpp
    src/CoadorV60.cpp
    src/BancadaCafe.cpp
    src/Motivo.cpp
    src/Receita.cpp
)

target_include_directories(v60_lib PUBLIC include)

target_compile_options(v60_lib PRIVATE
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror
)

add_executable(v60_app src/main.cpp)
target_link_libraries(v60_app PRIVATE v60_lib)
