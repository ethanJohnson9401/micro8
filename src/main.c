#include "cpu.h"
#include "loader.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <program.bin>\n", argv[0]);
    return 1;
  }

  CPU cpu;
  cpu_init(&cpu);

  if (!load_binary_program(&cpu, argv[1])) {
    return 1;
  }

  cpu_run(&cpu);

  return 0;
}
