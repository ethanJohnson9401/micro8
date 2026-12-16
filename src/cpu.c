#include "cpu.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

void cpu_init(CPU *cpu) {
  for (unsigned int i = 0; i < 4; i++) {
    cpu->registers[i] = 0;
  }

  for (unsigned int i = 0; i < 256; i++) {
    cpu->memory[i] = 0;
  }

  cpu->pc = 0;
  cpu->zero_flag = false;
  cpu->running = true;
}

bool cpu_load_program(CPU *cpu, const uint8_t *program, size_t length) {
  if (length > sizeof(cpu->memory)) {
    return false;
  }

  for (size_t i = 0; i < length; i++) {
    cpu->memory[i] = program[i];
  }

  cpu->pc = 0;

  return true;
}

uint8_t cpu_fetch(CPU *cpu) { return cpu->memory[cpu->pc++]; }

void cpu_step(CPU *cpu) {
  if (!cpu->running) {
    return;
  }

  uint8_t code = cpu_fetch(cpu);

  switch (code) {
  case OP_NOP:
    break;

  case OP_HALT:
    cpu->running = false;
    break;

  case OP_MOV: {
    uint8_t des = cpu_fetch(cpu);
    uint8_t src = cpu_fetch(cpu);

    if ((des > 3) || (src > 3)) {
      fprintf(stderr, "Error: Register operand is invalid 0x%02X or 0x%02X\n",
              (unsigned int)des, (unsigned int)src);
      cpu->running = false;
      break;
    }

    cpu->registers[des] = cpu->registers[src];
    break;
  }

  case OP_LOAD: {
    uint8_t des = cpu_fetch(cpu);
    uint8_t val = cpu_fetch(cpu);

    if (des > 3) {
      fprintf(stderr, "Error: Register operand is invalid 0x%02X\n",
              (unsigned int)des);
      cpu->running = false;
      break;
    }

    cpu->registers[des] = val;
    break;
  }

  case OP_ADD: {
    uint8_t des = cpu_fetch(cpu);
    uint8_t src = cpu_fetch(cpu);

    if ((des > 3) || (src > 3)) {
      fprintf(stderr, "Error: Invalid register operand\n");
      cpu->running = false;
      break;
    }

    cpu->registers[des] += cpu->registers[src];
    cpu->zero_flag = (cpu->registers[des] == 0);
    break;
  }

  case OP_SUB: {
    uint8_t des = cpu_fetch(cpu);
    uint8_t src = cpu_fetch(cpu);

    if ((des > 3) || (src > 3)) {
      fprintf(stderr, "Error: Invalid register operand\n");
      cpu->running = false;
      break;
    }

    cpu->registers[des] -= cpu->registers[src];
    cpu->zero_flag = (cpu->registers[des] == 0);
    break;
  }

  case OP_STORE: {
    uint8_t src_reg = cpu_fetch(cpu);
    uint8_t dest_mem = cpu_fetch(cpu);

    if (src_reg > 3) {
      fprintf(stderr, "Error: Invalid register operand\n");
      cpu->running = false;
      break;
    }

    cpu->memory[dest_mem] = cpu->registers[src_reg];

    break;
  }

  case OP_JMP: {
    cpu->pc = cpu_fetch(cpu);

    break;
  }

  case OP_JZ: {
    uint8_t dest_addr = cpu_fetch(cpu);

    if (cpu->zero_flag) {
      cpu->pc = dest_addr;
    }

    break;
  }

  case OP_PRINT: {
    uint8_t src_reg = cpu_fetch(cpu);

    if (src_reg > 3) {
      fprintf(stderr, "Error: Invalid register operand\n");
      cpu->running = false;
      break;
    }

    printf("%u\n", (unsigned int)cpu->registers[src_reg]);
    break;
  }

  default:
    fprintf(stderr, "Error: Unknown opcode 0x%02X\n", (unsigned int)code);
    cpu->running = false;
    break;
  }
}

void cpu_run(CPU *cpu) {
  while (cpu->running) {
    cpu_step(cpu);
  }
}
