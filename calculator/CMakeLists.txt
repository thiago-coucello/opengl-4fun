cmake_minimum_required(VERSION 3.10)
project(OpenGL_4_Fun)

# Configurar padrão C++
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Definir política OpenGL para usar bibliotecas legacy (compatível com OpenGL clássico)
if(POLICY CMP0072)
    cmake_policy(SET CMP0072 OLD)
endif()

# Encontrar dependências
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

# Incluir diretórios de headers
include_directories("include")

# Criar executável
add_executable(main 
    src/main.cpp 
    src/button.cpp 
    src/globals.cpp 
    src/ui.cpp 
    src/block.cpp 
    src/textblock.cpp
)

# Linkar bibliotecas
target_link_libraries(main 
    ${OPENGL_LIBRARIES} 
    ${GLUT_LIBRARIES}
)