cmake_minimum_required(VERSION 4.5)

project(microswaybar
    VERSION 0.1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(microswaybar
    src/main.c
    src/color.c
    src/systemstat.c
    src/localtime.c
    src/out.c
)

target_include_directories(microswaybar PRIVATE
    ${PROJECT_SOURCE_DIR}/headers
)

target_compile_options(microswaybar PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
    -O2
    -flto=thin
)

target_link_options(microswaybar PRIVATE
    -flto=thin
)

install(TARGETS microswaybar
    RUNTIME DESTINATION bin
)
