# CHIP-8 Emulator

A CHIP-8 emulator written from scratch in C++ using SDL3 for graphics 
and input. Built as a learning project to understand how emulators 
work at the level of fetch-decode-execute, memory mapping, and 
opcode-level debugging — a stepping stone toward a Game Boy emulator.

## Features

- Full CHIP-8 opcode set (35 instructions)
- 64×32 monochrome display rendered via SDL3
- 16-key hex keypad mapped to the keyboard
- Configurable cycle rate and display scaling
- Delay and sound timers

## Building

Requires Visual Studio. SDL3 is bundled in `include/` and `lib/` — no separate setup needed.

## Running

This emulator does not include game ROMs.
To try it out, grab some from:

- [Octojam archive](https://johnearnest.github.io/chip8Archive/)
- [Timendus's CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)

## License

This project is released under the MIT License
It bundles [SDL3](https://www.libsdl.org/), which is released under the [zlib licence](https://www.libsdl.org/license.php). 