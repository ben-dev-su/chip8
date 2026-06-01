#pragma once

#include "chip8.h"
#include <stdint.h>

void log_chip8_state(const chip8_t *chip8);
void log_opcode(char *header, uint16_t opcode);
