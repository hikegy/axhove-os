
# Axhove OS — Development Roadmap

This document describes the planned development stages of Axhove OS.

Axhove is currently in its foundation phase. Roadmap items represent goals, not completed features.

## Phase 0 — Project Foundation

- [x] Define the target architecture (x86_64).
- [x] Choose UEFI as the firmware interface.
- [x] Choose C++20 and x86_64 Assembly.
- [x] Define a modular monolithic kernel architecture.
- [x] Select CMake and Ninja as the build system.
- [ ] Document the complete development toolchain.
- [ ] Establish coding standards and contribution guidelines.
- [ ] Create a reproducible build environment.

## Phase 1 — Bootable Kernel (0.0.1)

Goal: Boot a minimal Axhove kernel in QEMU.

- [ ] Configure the Limine bootloader.
- [ ] Define the kernel entry point.
- [ ] Create the initial linker script.
- [ ] Configure freestanding C++ compilation.
- [ ] Produce a valid ELF64 kernel binary.
- [ ] Initialize serial output.
- [ ] Print "Welcome to Axhove OS".
- [ ] Implement a basic panic handler.
- [ ] Boot successfully in QEMU using UEFI.
- [ ] Document the build and boot process.

## Phase 2 — Early Kernel Initialization

- [ ] Establish the kernel execution environment.
- [ ] Initialize GDT.
- [ ] Initialize IDT.
- [ ] Configure CPU exception handling.
- [ ] Set up physical memory management.
- [ ] Set up virtual memory and paging.
- [ ] Initialize the basic interrupt infrastructure.
- [ ] Add basic kernel diagnostics.

## Phase 3 — Core Kernel Systems

- [ ] Implement kernel heap allocation.
- [ ] Implement a kernel scheduler.
- [ ] Introduce thread management.
- [ ] Add process management.
- [ ] Design inter-process communication (IPC).
- [ ] Implement system call infrastructure.
- [ ] Introduce the Virtual Filesystem (VFS).

## Phase 4 — Hardware Support

- [ ] Implement a basic timer subsystem.
- [ ] Add APIC support.
- [ ] Introduce PCI device discovery.
- [ ] Develop essential device drivers.
- [ ] Add storage device support.
- [ ] Investigate USB support.
- [ ] Introduce SMP support.

## Phase 5 — User Space

- [ ] Design the user-space ABI.
- [ ] Implement the initial init process.
- [ ] Introduce user-mode execution.
- [ ] Implement dynamic memory management for user space.
- [ ] Develop the standard user-space libraries.
- [ ] Introduce basic system services.
- [ ] Implement an initial shell.

## Phase 6 — Graphics and Desktop

- [ ] Acquire the UEFI GOP framebuffer.
- [ ] Implement a basic framebuffer interface.
- [ ] Develop a software rendering subsystem.
- [ ] Design the graphics server and compositor.
- [ ] Implement window management.
- [ ] Develop a UI toolkit.
- [ ] Create the initial desktop environment.

## Phase 7 — Long-Term Development

- [ ] Expand hardware compatibility.
- [ ] Improve security and isolation.
- [ ] Develop networking support.
- [ ] Improve graphics performance.
- [ ] Introduce GPU acceleration where feasible.
- [ ] Develop desktop applications.
- [ ] Improve system stability and performance.

## Development Principles

- Build incrementally.
- Keep the kernel freestanding.
- Test in QEMU before real hardware.
- Document architectural decisions.
- Avoid implementing multiple major subsystems simultaneously.
- Do not mark a feature complete until it has been tested.

## Status

Current milestone: Phase 0 — Project Foundation.

Next milestone: Phase 1 — Bootable Kernel (0.0.1).
