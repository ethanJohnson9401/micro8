# Micro8

Micro8 is an educational 8-bit CPU emulator written in C17.
It implements a custom instruction set architecture and demonstrates
the fundamental behavior of a programmable processor.

## Features

- Four 8-bit general-purpose registers
- 256 bytes of addressable memory
- 8-bit program counter
- Zero status flag
- Fetch-decode-execute cycle
- Ten machine-code instructions
- External binary program loading
- Command-line interface
- 25 automated CPU tests
- No external library dependencies

## Architecture

| Component        | Specification |
| ---------------- | ------------- |
| Architecture     | Von Neumann   |
| Data width       | 8 bits        |
| Registers        | R0-R3         |
| RAM              | 256 bytes     |
| Address width    | 8 bits        |
| Status flags     | Zero          |
| Instruction size | 1-3 bytes     |

## Instruction Set

| Opcode | Instruction | Operands            | Operation                |
| ------ | ----------- | ------------------- | ------------------------ |
| 0x00   | NOP         | None                | No operation             |
| 0x01   | LOAD        | Register, value     | Load immediate value     |
| 0x02   | MOV         | Destination, source | Copy register            |
| 0x03   | ADD         | Destination, source | Add registers            |
| 0x04   | SUB         | Destination, source | Subtract registers       |
| 0x05   | STORE       | Register, address   | Store register in memory |
| 0x06   | JMP         | Address             | Unconditional jump       |
| 0x07   | JZ          | Address             | Jump if zero flag is set |
| 0x08   | PRINT       | Register            | Print register value     |
| 0xFF   | HALT        | None                | Stop execution           |

Arithmetic results wrap modulo 256. ADD and SUB update
the zero flag.

## Building

Requirements:

- GCC or a compatible C17 compiler
- GNU Make

```sh
make
```

## Running

```sh
./micro8 examples/add.bin
```

Expected output:

```text
8
```

Another example:

```sh
./micro8 examples/countdown.bin
```

## Testing

```sh
make test
```

The test suite covers initialization, program loading,
instruction fetching, arithmetic, memory operations,
branching, execution, and invalid operands.

## Project Structure

```text
micro8/
├── examples/
├── src/
│   ├── cpu.c
│   ├── cpu.h
│   ├── loader.c
│   ├── loader.h
│   └── main.c
├── tests/
│   └── test_cpu.c
├── Makefile
└── README.md
```

## Limitations

Micro8 is an instruction-level emulator, not a cycle-accurate
hardware simulation. It currently supports raw binary programs
and does not include an assembler or debugger.

Runtime errors halt the CPU but do not currently propagate a
distinct exit status to the host operating system.

## Purpose

Micro8 was developed as an independent learning project to
explore C programming, CPU architecture, memory management,
machine code, and systems software development.

## Author

Ethan Johnson
