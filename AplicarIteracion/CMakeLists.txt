cmake_minimum_required(VERSION 4.0)
project(AplicarIteracion)

set(CMAKE_CXX_STANDARD 20)

add_executable(AplicarIteracion main.cpp
        BibliotecaPila/funcionesPila.cpp
        BibliotecaCola/funcionesCola.cpp
        BibliotecaABB/funcionesArbolBinarioBusqueda.cpp)
