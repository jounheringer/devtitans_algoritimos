cmake_minimum_required(VERSION 4.2)
project(devtitans_algoritimos C)

set(CMAKE_C_STANDARD 11)

# Questão 1
add_executable(listas listas.c)

# Questões 2, 3, 4
add_executable(arvbin arvbin.c)

# Questões 5, 6
add_executable(arvbinbusca arvbinbusca.c)

# Questão 7
add_executable(arvgen arvgen.c)
