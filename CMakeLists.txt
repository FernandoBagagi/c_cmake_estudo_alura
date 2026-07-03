cmake_minimum_required(VERSION 3.15)

# O projeto também pode ter a linguagem especificada (C)
project(c_cmake_estudo_alura C)

# Configura o padrão C (C11 é um excelente padrão atual)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)

# Pega todos os .c automaticamente na pasta src (e vigia por novos arquivos!)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.c)

# Cria o executável
add_executable(app ${SOURCES} main.c)

# Diz onde o 'app' deve procurar os arquivos .h (headers)
target_include_directories(app PRIVATE include)