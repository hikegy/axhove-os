
# Axhove OS

**Axhove** is an independent desktop operating system project targeting x86_64 computers with UEFI firmware.

> Status: Early development — project foundation and toolchain preparation.

## Project Goals

- Build an independent desktop operating system.
- Develop a custom kernel and user space.
- Use a modular monolithic kernel architecture.
- Develop the kernel primarily in freestanding C++20.
- Build a custom graphics subsystem and desktop environment.
- Test in QEMU before validating on real hardware.

## Current Technical Direction

| Area | Initial Decision |
|---|---|
| Target architecture | x86_64 |
| Firmware | UEFI |
| Kernel architecture | Modular Monolithic |
| Kernel language | C++20 (freestanding) |
| Low-level code | x86_64 Assembly |
| Bootloader | Limine |
| Boot protocol | Limine Boot Protocol |
| Initial graphics | UEFI GOP Framebuffer |
| Build system | CMake + Ninja |
| Emulator | QEMU |
| Development host | Kali Linux |

These decisions describe the intended architecture, not completed functionality.

## Repository Layout

```text
axhove-os/
├── boot/
├── docs/
│   ├── ARCHITECTURE.md
│   └── ROADMAP.md
├── kernel/
│   ├── arch/
│   │   └── x86_64/
│   ├── core/
│   ├── drivers/
│   └── include/
├── linker/
├── scripts/
├── .clang-format
├── .editorconfig
├── CONTRIBUTING.md
├── LICENSE
└── README.md
```

## Development Status

Axhove is currently in its foundation phase.

The first milestone is a reproducible build that boots a minimal ELF64 kernel in QEMU through UEFI and writes diagnostic output to the serial console.

See:

- [Development Roadmap](docs/ROADMAP.md)
- [Architecture Documentation](docs/ARCHITECTURE.md)
- [Contribution Guidelines](CONTRIBUTING.md)

## Building

Build instructions will be added when the initial compiler configuration and boot process are implemented.

The kernel will be compiled using a freestanding target:

`x86_64-unknown-none-elf`

The build must not silently substitute a Linux host target for the kernel target.

## Contributing

Read [CONTRIBUTING.md](CONTRIBUTING.md) before making changes.

Keep changes small, document architectural decisions, and test new functionality.

## License

See the [LICENSE](LICENSE) file for licensing terms.
