# sdlql: the Sinclair QL with SDL 3.
#
#   cmake -S . -B build -G Ninja && cmake --build build
#   build/sdlql --help
#
# The QL itself is esp32ql's (../esp32ql/components/ql, platform
# independent), the runtime sdlemu's (../sdlemu), the 68008 (Musashi's
# 68000) esp32emu's (../esp32emu): all four cloned side by side.
cmake_minimum_required(VERSION 3.20)
project(sdlql C)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
endif()

set(ESP32QL_DIR "${CMAKE_CURRENT_LIST_DIR}/../esp32ql" CACHE PATH "esp32ql checkout: the QL")
if(NOT EXISTS "${ESP32QL_DIR}/components/ql/include/ql.h")
    message(FATAL_ERROR "No esp32ql at ${ESP32QL_DIR}: clone github.com/rlucencic/esp32ql beside sdlql")
endif()

add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../sdlemu" sdlemu)

file(GLOB QL_SOURCES CONFIGURE_DEPENDS "${ESP32QL_DIR}/components/ql/*.c")
add_executable(sdlql
    src/main.c
    src/keymap.c
    src/settings.c
    src/rom_store.c
    src/serial.c
    ${QL_SOURCES})
target_include_directories(sdlql PRIVATE
    src
    "${ESP32QL_DIR}/components/ql/include"
    "${ESP32QL_DIR}/components/ql")
# Musashi as esp32ql's sdkconfig has it: the 68000, no options. The QL's
# clock the computer's, as on the boards (the core's host build counts the
# emulated time instead)
target_compile_definitions(sdlql PRIVATE QL_WALL_CLOCK)
sdlemu_add_cores(sdlql musashi)
# The web page's packer: QL files put on a new cartridge and floppy disk
# (esp32ql's main/web/qlfiles.js)
sdlemu_embed(sdlql "${ESP32QL_DIR}/main/web/qlfiles.js" qlfiles_js)
target_link_libraries(sdlql PRIVATE sdlemu)
target_compile_options(sdlql PRIVATE -Wall -Wextra -Wno-unused-parameter -Wno-unused-result)

install(TARGETS sdlql)
