#include "loader.h"
#include <stdio.h>

bool load_binary_program(CPU *cpu, const char *path) {
  FILE *file = fopen(path, "rb");

  if (file == NULL) {
    perror("Error opening program");
    return false;
  }

  uint8_t buffer[sizeof(cpu->memory) + 1];

  size_t bytes_read = fread(buffer, 1, sizeof(buffer), file);

  if (ferror(file)) {
    fprintf(stderr, "Error: Failed to read program file\n");
    fclose(file);
    return false;
  }

  if (fclose(file) != 0) {
    perror("Error closing program");
    return false;
  }

  if (bytes_read == 0) {
    fprintf(stderr, "Error: Program file is empty\n");
    return false;
  }

  if (bytes_read > sizeof(cpu->memory)) {
    fprintf(stderr, "Error: Program exceeds memory capacity\n");
    return false;
  }

  return cpu_load_program(cpu, buffer, bytes_read);
}
