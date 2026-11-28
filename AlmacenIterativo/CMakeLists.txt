cmake_minimum_required(VERSION 4.0)
project(AlmacenIterativo)

set(CMAKE_CXX_STANDARD 20)

add_executable(AlmacenIterativo main.cpp
        BibliotecaABB/funcionesArbolBinarioBusqueda.cpp
        BibliotecaCola/funcionesCola.cpp
        BibliotecaPila/funcionesPila.cpp)
