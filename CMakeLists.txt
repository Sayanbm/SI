# CMake configuration for si_uart_library

add_library(si STATIC
    si.c
)

target_include_directories(si PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)


target_link_libraries(si
    pico_stdlib
)
