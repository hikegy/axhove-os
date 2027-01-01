
# Axhove OS Architecture

## 1. General Overview

Axhove is an independent desktop operating system targeting x86_64 computers.

- System type: Desktop Operating System
- CPU architecture: x86_64
- Firmware: UEFI
- Kernel architecture: Modular Monolithic
- Kernel language: C++20
- Low-level language: x86_64 Assembly
- Kernel binary format: ELF64

## 2. Boot Architecture

Initial boot flow:

UEFI Firmware
    |
    v
Limine Bootloader
    |
    v
Limine Boot Protocol
    |
    v
Axhove Kernel (ELF64)
    |
    v
Kernel Initialization

Limine is the initial bootloader choice.

The bootloader is responsible for loading the kernel and providing the boot information required by the kernel.

## 3. Kernel Architecture

The kernel follows a modular monolithic design.

Planned subsystems:

- arch: CPU and architecture-specific functionality.
- boot: Boot protocol and early initialization.
- mm: Physical and virtual memory management.
- interrupts: Interrupt and exception handling.
- scheduler: Thread scheduling.
- process: Process management.
- ipc: Inter-process communication.
- vfs: Virtual filesystem.
- drivers: Hardware drivers.
- syscall: System call interface.
- security: Kernel security mechanisms.

These are planned subsystems. They are not necessarily implemented yet.

## 4. Graphics Architecture

The graphics subsystem will be developed independently.

Initial development stages:

1. UEFI GOP framebuffer.
2. Basic framebuffer abstraction.
3. Software rendering.
4. Compositor.
5. Window management.
6. UI toolkit.
7. Desktop environment.

GPU acceleration is a long-term goal.

## 5. User Space

Planned user-space components:

- init process
- system services
- standard libraries
- shell
- desktop environment
- applications

The graphical environment is intended to run in user space.

## 6. Filesystem Architecture

The initial filesystem architecture will use a Virtual Filesystem (VFS).

FAT32 is a candidate for the first filesystem implementation.

A custom Axhove filesystem may be considered in the future.

## 7. Development Environment

Primary development host:

- Kali Linux x86_64
- Visual Studio Code

Planned tools:

- Clang / LLVM
- LLD
- NASM
- CMake
- Ninja
- Git
- QEMU
- GDB
- OVMF
- xorriso

## 8. Compilation Model

The kernel must be compiled as freestanding code.

The planned Clang target is:

x86_64-unknown-none-elf

The kernel must not depend on the host operating system runtime or standard C++ runtime.

Compiler and linker configuration must explicitly target the kernel environment.

## 9. Testing Strategy

Primary testing environment:

- QEMU
- OVMF UEFI firmware

Real hardware testing will be introduced after the initial boot process becomes reliable.

## 10. Current Implementation Status

Axhove is in the foundation phase.

The architecture described in this document represents the intended design. It does not imply that the listed subsystems have already been implemented.
