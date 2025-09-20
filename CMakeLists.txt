cmake_minimum_required(VERSION 3.16)
project(csnake LANGUAGES CXX)

# Standard C++ moderno
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Attiva warning e debug
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -pedantic -ggdb)
elseif(MSVC)
    add_compile_options(/W4 /permissive- /Zi)
endif()

# Trova SDL3 usando pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED sdl3)

# Sorgenti
set(SOURCES
    main.cpp
    game.cpp
    snake.cpp
    food.cpp
    render.cpp
    utility.cpp
)

set(HEADERS
    game.hpp
    snake.hpp
    food.hpp
    render.hpp
    utility.hpp
)

# Eseguibile
add_executable(csnake ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(csnake PRIVATE ${SDL3_INCLUDE_DIRS})

# Librerie
target_link_libraries(csnake PRIVATE ${SDL3_LIBRARIES})

# Opzioni specifiche per macOS (se usi brew)
if(APPLE)
    target_link_directories(csnake PRIVATE ${SDL3_LIBRARY_DIRS})
endif()