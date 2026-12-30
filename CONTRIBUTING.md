# Contributing to Axhove

Axhove is in early development. Correctness and understanding matter more than the amount of code produced.

## Before changing code

1. Read `README.md` and `docs/ARCHITECTURE.md`.
2. Check the roadmap to understand the current milestone.
3. Open an issue or write a short proposal for architectural changes.
4. Keep each change focused and explain why it is needed.

## Code guidelines

- Use clear names and small functions.
- Keep architecture-specific code under `kernel/arch/<architecture>/`.
- Avoid hosted C++ assumptions in kernel code.
- Do not introduce exceptions, RTTI, global constructors, or dynamic allocation into early kernel code unless the runtime support is deliberately implemented.
- Document assumptions about interrupts, locking, memory ownership, and execution context.
- Do not silently change compiler flags or linker behavior.

## Commit messages

Use short, descriptive messages, for example:

- `docs: add initial architecture notes`
- `build: add x86_64 cross toolchain`
- `kernel: add serial logging`

## Testing

Every kernel change should include the relevant build and QEMU test steps. Hardware testing must be done only after a known-good recovery path is available.
