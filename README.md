# Axhove OS

**Axhove** is an independent desktop operating system project targeting `x86_64` computers with UEFI firmware.

> Status: early development / architecture and toolchain preparation.

## Project goals

- Build a desktop operating system with an independently developed kernel and user space.
- Start with a modular monolithic kernel written primarily in freestanding C++.
- Develop and test in QEMU before validating on real hardware.
- Build a custom graphics stack and desktop environment over time.

## Current technical direction

| Area | Initial decision |
|---|---|
| Target architecture | x86_64 |
| Firmware | UEFI |
| Kernel architecture | Modular monolithic |
| Kernel language | C++20 (freestanding) |
| Low-level code | x86_64 Assembly |
| Boot protocol | Limine (provisional) |
| Initial graphics | UEFI GOP framebuffer |
| Build system | CMake + Ninja |
| Emulator | QEMU |
| Host development OS | Kali Linux |

These are project decisions, not a claim that every subsystem is already implemented.

## Repository layout

```text
axhove-os/
├── boot/                 # Bootloader configuration and related assets
├── docs/                 # Architecture and engineering documentation
├── kernel/
│   ├── arch/x86_64/      # CPU-specific code
│   ├── core/             # Architecture-independent kernel code
│   ├── drivers/          # Device drivers
│   └── include/          # Kernel headers
├── linker/               # Linker scripts
├── scripts/              # Build and development scripts
└── website/              # Private project website
```

## Development status

The project is in its foundation phase. The first milestone is a reproducible build that boots a minimal kernel in QEMU and writes diagnostic output to the serial console.

See [the roadmap](docs/ROADMAP.md) and [architecture notes](docs/ARCHITECTURE.md).

## Building

Build instructions will be added once the cross-compilation toolchain and boot configuration are pinned down. Do not use the host compiler as a substitute for the planned `x86_64-elf` toolchain without explicitly documenting that decision.

## Contributing

Read [CONTRIBUTING.md](CONTRIBUTING.md) before making changes. During early development, keep changes small and explain the reason for each architectural decision.

## License

No license has been selected yet. Until one is added, all rights are reserved by the copyright holder. Do not assume this repository is open source or reuse its code without permission.
