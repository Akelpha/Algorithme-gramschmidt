cmake_minimum_required(VERSION 3.16)
project(GramSchmidtGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(gramschmidt_gui main.cpp gramschmidt.h)
target_link_libraries(gramschmidt_gui PRIVATE Qt6::Widgets)