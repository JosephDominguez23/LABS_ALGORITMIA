cmake_minimum_required(VERSION 4.0)
project(20242165_LAB5_P1)

set(CMAKE_CXX_STANDARD 20)

add_executable(20242165_LAB5_P1 main.cpp
        BibliotecaABB/funcionesArbolBinarioBusqueda.cpp
        BibliotecaCola/funcionesCola.cpp
        BibliotecaPila/funcionesPila.cpp)
