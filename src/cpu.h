#ifndef MICRO8_CPU_H
#define MICRO8_CPU_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint8_t registers[4];
  uint8_t memory[256];
  uint8_t pc;
  bool zero_flag;
  bool running;
} CPU;

typedef enum {
  OP_NOP = 0x00,
  OP_LOAD = 0x01,
  OP_MOV = 0x02,
  OP_ADD = 0x03,
  OP_SUB = 0x04,
  OP_STORE = 0x05,
  OP_JMP = 0x06,
  OP_JZ = 0x07,
  OP_PRINT = 0x08,
  OP_HALT = 0xFF
} Opcode;

void cpu_init(CPU *cpu);

bool cpu_load_program(CPU *cpu, const uint8_t *program, size_t length);

uint8_t cpu_fetch(CPU *cpu);

void cpu_step(CPU *cpu);

void cpu_run(CPU *cpu);

#endif
