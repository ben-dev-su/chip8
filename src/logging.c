#include "chip8.h"
#include <stdio.h>
#include <string.h>

#define RED "\x1b[38;2;216;100;126m"
#define YELLOW "\x1b[38;2;240;176;112m"
#define PURPLE "\x1b[38;2;187;157;189m"
#define GREEN "\x1b[38;2;114;149;93m"
#define RESET "\x1b[0m"
#define BOLD "\x1b[1m"
#define DIM "\x1b[2m"
#define MUTED "\x1b[38;5;245m"

static chip8_t prev_state = {0};
static uint64_t cycle = 0;

static char *hl(uint16_t curr, uint16_t prev) {
  char *res = curr != prev ? GREEN BOLD : "";
  return res;
}

void log_chip8_state(const chip8_t *chip8) {

  fprintf(stderr,
          "+- " BOLD "chip8" RESET
          " ------------------------------------------------+\n" RESET
          "|  " MUTED "PC" RESET " %s0x%04X " RESET "| " MUTED "I" RESET
          " %s0x%04X " RESET "| " MUTED "OP" RESET " %s0x%04X " RESET "| " MUTED
          "DT" RESET " %s0x%02X " RESET "| " MUTED "ST" RESET " %s0x%02X " RESET
          " |\n",
          hl(chip8->pc, prev_state.pc), chip8->pc, hl(chip8->I, prev_state.I),
          chip8->I, hl(chip8->opcode, prev_state.opcode), chip8->opcode,
          hl(chip8->delay_timer, prev_state.delay_timer), chip8->delay_timer,
          hl(chip8->sound_timer, prev_state.sound_timer), chip8->sound_timer);

  fprintf(stderr, "+- " BOLD "V0-VF " RESET
                  "------------------------------------------------+\n");

  for (size_t i = 0; i < 16; i++) {
    fprintf(stderr, "|  " MUTED "V%zX" RESET "  %s0x%02X  " RESET, i,
            hl(chip8->v[i], prev_state.v[i]), chip8->v[i]);
    if (i % 4 == 3) {
      fprintf(stderr, "     |\n");
    }
  }

  fprintf(stderr, "+-" BOLD " stack " RESET
                  "------------------------------------------------+\n");

  fprintf(stderr, "|  " MUTED "depth" RESET " %2u  ", chip8->stack.top);
  for (size_t i = 0; i < chip8->stack.top; i++) {
    fprintf(stderr, "0x%03X ", chip8->stack.arr[i]);
    if (i % 4 == 3)
      fprintf(stderr, "     \n");
  }
  fprintf(stderr, "                                           \n");

  fprintf(stderr,
          "+- " BOLD "Cycle" RESET
          " ------------------------------------------------+\n"
          "|  " BOLD "%10lu " RESET
          "                                           |\n",
          cycle++);

  fprintf(stderr, "+- " BOLD "Keys " RESET
                  "-------------------------------------------------+\n");

  for (size_t i = 0; i < 16; i++) {
    fprintf(stderr, "|  " MUTED "K%zX" RESET "  %s0x%02X  " RESET, i,
            hl(chip8->keys[i], prev_state.keys[i]), chip8->keys[i]);
    if (i % 4 == 3) {
      fprintf(stderr, "     |\n");
    }
  }
  fprintf(stderr,
          "+--------------------------------------------------------+\n\n");
  memcpy(&prev_state, chip8, sizeof(*chip8));
}

void log_opcode(char *header, uint16_t opcode) {
  fprintf(stderr,
          "+- " BOLD "%s" RESET " ---------------------------------------+\n"
          "|  " RED "0x%04x " RESET
          "                                               |\n",
          header, opcode);
}
