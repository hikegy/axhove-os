
cmake_minimum_required(VERSION 3.25)

project(AxhoveOS
    VERSION 0.0.1
    LANGUAGES CXX ASM_NASM
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(axhove_kernel
    kernel/core/main.cpp
    kernel/core/limine_requests.cpp
    kernel/arch/x86_64/entry.asm
    kernel/arch/x86_64/serial.cpp
    kernel/drivers/graphics/framebuffer.cpp
    kernel/drivers/graphics/font.cpp
    kernel/drivers/graphics/terminal.cpp
    kernel/drivers/input/keyboard.cpp
    kernel/arch/x86_64/idt.cpp
    kernel/arch/x86_64/interrupts.asm
    kernel/arch/x86_64/pic.cpp
)

set_target_properties(axhove_kernel PROPERTIES
    OUTPUT_NAME "axhove"
    SUFFIX ".elf"
    LINKER_LANGUAGE CXX
)

target_compile_options(axhove_kernel PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:
        -ffreestanding
        -fno-exceptions
        -fno-rtti
        -fno-stack-protector
        -fno-pic
        -fno-pie
        -mcmodel=kernel
        -mno-red-zone
        -Wall
        -Wextra
        -Wpedantic
    >
)

target_link_options(axhove_kernel PRIVATE
    -nostdlib
    -static
    -no-pie
    -fuse-ld=lld
    -Wl,-T,${CMAKE_SOURCE_DIR}/linker/kernel.ld
    -Wl,--build-id=none
    -Wl,-z,max-page-size=0x1000
)

target_include_directories(axhove_kernel PRIVATE
    ${CMAKE_SOURCE_DIR}/kernel/include
    ${CMAKE_SOURCE_DIR}/kernel/drivers/graphics
    ${CMAKE_SOURCE_DIR}/kernel/drivers/input
)
message(STATUS "Axhove OS version: ${PROJECT_VERSION}")
message(STATUS "Target: x86_64-unknown-none-elf")
message(STATUS "Kernel: freestanding C++20")
