cmake_minimum_required(VERSION 3.16)
project(v60 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# liga e desliga a janela Qt: cmake -B build -DV60_GUI=OFF
option(V60_GUI "Constroi a interface grafica (Qt)" ON)

set(AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror
)

# nucleo: nao conhece o Qt nem o terminal
add_library(v60_lib
    src/EquipamentoCafe.cpp
    src/MoedorManual.cpp
    src/CoadorV60.cpp
    src/BancadaCafe.cpp
    src/Motivo.cpp
    src/Receita.cpp
)
target_include_directories(v60_lib PUBLIC include)
target_compile_options(v60_lib PRIVATE ${AVISOS})

# terminal
add_executable(v60_terminal src/terminal/main.cpp)
target_link_libraries(v60_terminal PRIVATE v60_lib)
target_compile_options(v60_terminal PRIVATE ${AVISOS})

# janela Qt (tudo do Qt fica dentro do if)
if(V60_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(v60_gui
        src/gui/main.cpp
        src/gui/JanelaV60.cpp
        src/gui/JanelaV60.hpp
    )
    target_link_libraries(v60_gui PRIVATE v60_lib Qt6::Widgets)
    target_compile_options(v60_gui PRIVATE ${AVISOS})
endif()
