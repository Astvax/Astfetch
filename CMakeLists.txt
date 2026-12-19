cmake_minimum_required(VERSION 3.16)

project(AstFetch
    VERSION 0.1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(Curses REQUIRED)

add_executable(astfetch
    src/main.c
    src/colors.c
    src/system_info.c
    src/logo.c
)

target_include_directories(astfetch PRIVATE
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(astfetch PRIVATE
    ${CURSES_LIBRARIES}
)

target_compile_options(astfetch PRIVATE
    -Wall
    -Wextra
)
