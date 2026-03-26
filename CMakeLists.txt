cmake_minimum_required(VERSION 3.28)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(arm-c-bootstrap C ASM)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(arm-c-bootstrap
        start.s
        main.c
)

target_compile_options(arm-c-bootstrap PRIVATE
        -ffreestanding
        -Wall
        -Wextra
)

target_link_options(arm-c-bootstrap PRIVATE
        -T${CMAKE_CURRENT_SOURCE_DIR}/link.ld
        -nostdlib
        -nostartfiles
        -Wl,--build-id=none
        -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/arm-c-bootstrap.map
)
