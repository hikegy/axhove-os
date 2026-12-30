# Axhove OS Architecture

## General

- Type: Desktop Operating System
- Architecture: x86_64
- Firmware: UEFI
- Kernel: Modular Monolithic

## Kernel

- Language: C++20
- Assembly: x86_64
- Binary Format: ELF64

## Boot

- Bootloader: Limine
- Boot Protocol: Limine
- Firmware Interface: UEFI

## Graphics

- Custom Graphics Subsystem
- Initial Backend: UEFI GOP Framebuffer

## Development

- Host OS: Linux
- Editor: Visual Studio Code
- Emulator: QEMU