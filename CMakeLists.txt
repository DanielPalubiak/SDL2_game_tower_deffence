cmake_minimum_required(VERSION 3.16)

project(SDLpro C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)
pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)


add_executable(main scr/main.c scr/menu.c scr/button.c
 scr/map.c
    scr/sprite_manager.c
    scr/game.c
    scr/enemy.c
    scr/turret.c
    scr/wave.c)
target_include_directories(main PRIVATE include)


target_compile_options(main PRIVATE
    -g -O0 -Wall -Wextra
    -fsanitize=address,undefined
)
target_link_options(main PRIVATE
    -fsanitize=address,undefined
)

target_link_libraries(main PRIVATE
    PkgConfig::SDL2
    PkgConfig::SDL2_IMAGE
    PkgConfig::SDL2_TTF
    PkgConfig::SDL2_MIXER
    m
)