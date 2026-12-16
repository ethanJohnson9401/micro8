#include "../src/cpu.h"
#include <assert.h>
#include <stdio.h>

#ifdef NDEBUG
#error "Tests must be compiled with assertions enabled."
#endif

/* ==================== INITIALIZATION ==================== */

void test_cpu_init(void) {
  CPU cpu;
  cpu_init(&cpu);

  for (size_t i = 0; i < sizeof(cpu.registers) / sizeof(cpu.registers[0]);
       i++) {
    assert(cpu.registers[i] == 0);
  }

  for (size_t i = 0; i < sizeof(cpu.memory) / sizeof(cpu.memory[0]); i++) {
    assert(cpu.memory[i] == 0);
  }

  assert(cpu.pc == 0);
  assert(cpu.zero_flag == false);
  assert(cpu.running == true);
}

/* ==================== PROGRAM LOADING ==================== */

void test_cpu_load_program(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.pc = 1;

  const uint8_t program[] = {OP_LOAD, 0, 42, OP_HALT};

  bool loaded = cpu_load_program(&cpu, program, sizeof(program));
  assert(loaded);

  for (size_t i = 0; i < sizeof(program); i++) {
    assert(cpu.memory[i] == program[i]);
  }

  assert(cpu.pc == 0);
}

void test_cpu_load_maximum_program(void) {
  CPU cpu;
  cpu_init(&cpu);

  uint8_t program[256];

  for (size_t i = 0; i < sizeof(program); i++) {
    program[i] = (uint8_t)i;
  }

  bool loaded = cpu_load_program(&cpu, program, sizeof(program));
  assert(loaded);

  for (size_t i = 0; i < sizeof(program); i++) {
    assert(cpu.memory[i] == program[i]);
  }
}

void test_cpu_load_oversized_program(void) {
  CPU cpu;
  cpu_init(&cpu);

  const uint8_t program[257] = {OP_HALT};

  cpu.pc = 1;

  bool loaded = cpu_load_program(&cpu, program, sizeof(program));
  assert(!loaded);

  for (size_t i = 0; i < sizeof(cpu.memory); i++) {
    assert(cpu.memory[i] == 0);
  }

  assert(cpu.pc == 1);
}

/* ==================== INSTRUCTION FETCHING ==================== */

void test_cpu_fetch(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.memory[0] = 0xAB;
  cpu.memory[1] = 0xCD;

  uint8_t first = cpu_fetch(&cpu);

  assert(first == 0xAB);
  assert(cpu.pc == 1);

  uint8_t second = cpu_fetch(&cpu);

  assert(second == 0xCD);
  assert(cpu.pc == 2);
}

void test_cpu_fetch_wraparound(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.pc = 255;

  cpu.memory[255] = 0xAB;
  cpu.memory[0] = 0xCD;

  uint8_t first = cpu_fetch(&cpu);

  assert(first == 0xAB);
  assert(cpu.pc == 0);

  uint8_t second = cpu_fetch(&cpu);

  assert(second == 0xCD);
  assert(cpu.pc == 1);
}

/* ==================== DATA MOVEMENT ==================== */

void test_nop(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.memory[0] = OP_NOP;
  cpu.registers[0] = 42;
  cpu.zero_flag = true;

  cpu_step(&cpu);

  assert(cpu.pc == 1);
  assert(cpu.registers[0] == 42);
  assert(cpu.zero_flag);
  assert(cpu.running);
}

void test_load(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.memory[0] = OP_LOAD;
  cpu.memory[1] = 3;
  cpu.memory[2] = 42;

  cpu.zero_flag = true;

  cpu_step(&cpu);

  assert(cpu.registers[3] == 42);
  assert(cpu.pc == 3);
  assert(cpu.zero_flag);
  assert(cpu.running);
}

void test_mov(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[2] = 75;
  cpu.zero_flag = true;

  cpu.memory[0] = OP_MOV;
  cpu.memory[1] = 1;
  cpu.memory[2] = 2;

  cpu_step(&cpu);

  assert(cpu.registers[1] == 75);
  assert(cpu.registers[2] == 75);
  assert(cpu.pc == 3);
  assert(cpu.zero_flag);
}

/* ==================== ARITHMETIC ==================== */

void test_add(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[0] = 10;
  cpu.registers[1] = 20;
  cpu.zero_flag = true;

  cpu.memory[0] = OP_ADD;
  cpu.memory[1] = 0;
  cpu.memory[2] = 1;

  cpu_step(&cpu);

  assert(cpu.registers[0] == 30);
  assert(cpu.registers[1] == 20);
  assert(!cpu.zero_flag);
  assert(cpu.pc == 3);
}

void test_add_overflow(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[0] = 255;
  cpu.registers[1] = 1;

  cpu.memory[0] = OP_ADD;
  cpu.memory[1] = 0;
  cpu.memory[2] = 1;

  cpu_step(&cpu);

  assert(cpu.registers[0] == 0);
  assert(cpu.zero_flag);
}

void test_sub(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[0] = 20;
  cpu.registers[1] = 10;
  cpu.zero_flag = true;

  cpu.memory[0] = OP_SUB;
  cpu.memory[1] = 0;
  cpu.memory[2] = 1;

  cpu_step(&cpu);

  assert(cpu.registers[0] == 10);
  assert(cpu.registers[1] == 10);
  assert(!cpu.zero_flag);
  assert(cpu.pc == 3);
}

void test_sub_zero(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[0] = 10;
  cpu.registers[1] = 10;

  cpu.memory[0] = OP_SUB;
  cpu.memory[1] = 0;
  cpu.memory[2] = 1;

  cpu_step(&cpu);

  assert(cpu.registers[0] == 0);
  assert(cpu.zero_flag);
}

void test_sub_underflow(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[0] = 0;
  cpu.registers[1] = 1;

  cpu.memory[0] = OP_SUB;
  cpu.memory[1] = 0;
  cpu.memory[2] = 1;

  cpu_step(&cpu);

  assert(cpu.registers[0] == 255);
  assert(!cpu.zero_flag);
}

/* ==================== MEMORY OPERATIONS ==================== */

void test_store(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[0] = 42;
  cpu.zero_flag = true;

  cpu.memory[0] = OP_STORE;
  cpu.memory[1] = 0;
  cpu.memory[2] = 255;

  cpu_step(&cpu);

  assert(cpu.memory[255] == 42);
  assert(cpu.registers[0] == 42);
  assert(cpu.pc == 3);
  assert(cpu.zero_flag);
}

/* ==================== BRANCHING ==================== */

void test_jmp(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.memory[0] = OP_JMP;
  cpu.memory[1] = 0x20;
  cpu.zero_flag = true;

  cpu_step(&cpu);

  assert(cpu.pc == 0x20);
  assert(cpu.zero_flag);
}

void test_jz_taken(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.zero_flag = true;

  cpu.memory[0] = OP_JZ;
  cpu.memory[1] = 0x20;

  cpu_step(&cpu);

  assert(cpu.pc == 0x20);
  assert(cpu.zero_flag);
}

void test_jz_not_taken(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.zero_flag = false;

  cpu.memory[0] = OP_JZ;
  cpu.memory[1] = 0x20;

  cpu_step(&cpu);

  assert(cpu.pc == 2);
  assert(!cpu.zero_flag);
}

/* ==================== OUTPUT ==================== */

void test_print(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.registers[0] = 42;
  cpu.zero_flag = true;

  cpu.memory[0] = OP_PRINT;
  cpu.memory[1] = 0;

  cpu_step(&cpu);

  assert(cpu.pc == 2);
  assert(cpu.registers[0] == 42);
  assert(cpu.zero_flag);
  assert(cpu.running);
}

/* ==================== EXECUTION ==================== */

void test_halt(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.memory[0] = OP_HALT;

  cpu_step(&cpu);

  assert(!cpu.running);
  assert(cpu.pc == 1);
}

void test_step_while_halted(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.running = false;
  cpu.memory[0] = OP_LOAD;
  cpu.memory[1] = 0;
  cpu.memory[2] = 42;

  cpu_step(&cpu);

  assert(cpu.pc == 0);
  assert(cpu.registers[0] == 0);
  assert(!cpu.running);
}

void test_cpu_run(void) {
  CPU cpu;
  cpu_init(&cpu);

  const uint8_t program[] = {OP_LOAD, 0,      5, OP_LOAD, 1,
                             3,       OP_ADD, 0, 1,       OP_HALT};

  bool loaded = cpu_load_program(&cpu, program, sizeof(program));
  assert(loaded);

  cpu_run(&cpu);

  assert(cpu.registers[0] == 8);
  assert(cpu.registers[1] == 3);
  assert(cpu.pc == sizeof(program));
  assert(!cpu.running);
  assert(!cpu.zero_flag);
}

void test_countdown_loop(void) {
  CPU cpu;
  cpu_init(&cpu);

  const uint8_t program[] = {
      OP_LOAD, 0,    5, /* 0x00 */
      OP_LOAD, 1,    1, /* 0x03 */
      OP_SUB,  0,    1, /* 0x06 */
      OP_JZ,   0x0D,    /* 0x09 */
      OP_JMP,  0x06,    /* 0x0B */
      OP_HALT           /* 0x0D */
  };

  bool loaded = cpu_load_program(&cpu, program, sizeof(program));
  assert(loaded);

  /* Limit execution to prevent hanging if branching is broken. */
  for (size_t i = 0; i < 100 && cpu.running; i++) {
    cpu_step(&cpu);
  }

  assert(cpu.registers[0] == 0);
  assert(cpu.registers[1] == 1);
  assert(cpu.zero_flag);
  assert(!cpu.running);
}

/* ==================== ERROR HANDLING ==================== */

void test_invalid_opcode(void) {
  CPU cpu;
  cpu_init(&cpu);

  cpu.memory[0] = 0xFE;

  cpu_step(&cpu);

  assert(!cpu.running);
}

void test_invalid_registers(void) {
  const uint8_t programs[][3] = {
      {OP_LOAD, 4, 42}, {OP_MOV, 4, 0},     {OP_MOV, 0, 4},
      {OP_ADD, 4, 0},   {OP_ADD, 0, 4},     {OP_SUB, 4, 0},
      {OP_SUB, 0, 4},   {OP_STORE, 4, 255}, {OP_PRINT, 4, 0}};

  for (size_t i = 0; i < sizeof(programs) / sizeof(programs[0]); i++) {

    CPU cpu;
    cpu_init(&cpu);

    bool loaded = cpu_load_program(&cpu, programs[i], sizeof(programs[i]));

    assert(loaded);

    cpu_step(&cpu);

    assert(!cpu.running);
  }
}

/* ==================== TEST RUNNER ==================== */

#define RUN_TEST(test)                                                         \
  do {                                                                         \
    test();                                                                    \
    printf("[PASS] %s\n", #test);                                              \
  } while (0)

int main(void) {
  printf("=== Micro8 CPU Test Suite ===\n\n");

  RUN_TEST(test_cpu_init);

  RUN_TEST(test_cpu_load_program);
  RUN_TEST(test_cpu_load_maximum_program);
  RUN_TEST(test_cpu_load_oversized_program);

  RUN_TEST(test_cpu_fetch);
  RUN_TEST(test_cpu_fetch_wraparound);

  RUN_TEST(test_nop);
  RUN_TEST(test_load);
  RUN_TEST(test_mov);

  RUN_TEST(test_add);
  RUN_TEST(test_add_overflow);
  RUN_TEST(test_sub);
  RUN_TEST(test_sub_zero);
  RUN_TEST(test_sub_underflow);

  RUN_TEST(test_store);

  RUN_TEST(test_jmp);
  RUN_TEST(test_jz_taken);
  RUN_TEST(test_jz_not_taken);

  RUN_TEST(test_print);

  RUN_TEST(test_halt);
  RUN_TEST(test_step_while_halted);
  RUN_TEST(test_cpu_run);
  RUN_TEST(test_countdown_loop);

  RUN_TEST(test_invalid_opcode);
  RUN_TEST(test_invalid_registers);

  printf("\nAll 25 tests passed!\n");

  return 0;
}
