#include "backend.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_WIDTH 64
#define WINDOW_HEIGHT 32
#define WINDOW_SCALE 10
#define WINDOW_TITLE "Chip8"

static bool initialise_sdl(sdl_t *sdl) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL initialisation failed: %s\n",
                 SDL_GetError());

    return false;
  }

  int width = WINDOW_WIDTH * WINDOW_SCALE;
  int height = WINDOW_HEIGHT * WINDOW_SCALE;
  if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, width, height, 0, &sdl->window,
                                   &sdl->renderer)) {

    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to create: %s\n",
                 SDL_GetError());
    return false;
  }
  return true;
}

bool setup_backend(sdl_t *sdl) { return initialise_sdl(sdl); }
#define SDLK_0 0x00000030u /**< '0' */
#define SDLK_1 0x00000031u /**< '1' */
#define SDLK_2 0x00000032u /**< '2' */
#define SDLK_3 0x00000033u /**< '3' */
#define SDLK_4 0x00000034u /**< '4' */
#define SDLK_5 0x00000035u /**< '5' */
#define SDLK_6 0x00000036u /**< '6' */
#define SDLK_7 0x00000037u /**< '7' */
#define SDLK_8 0x00000038u /**< '8' */
#define SDLK_9 0x00000039u /**< '9' */
#define SDLK_A 0x00000061u /**< 'a' */
#define SDLK_B 0x00000062u /**< 'b' */
#define SDLK_C 0x00000063u /**< 'c' */
#define SDLK_D 0x00000064u /**< 'd' */
#define SDLK_E 0x00000065u /**< 'e' */
#define SDLK_F 0x00000066u /**< 'f' */
//  CHIP8 keypad   |   WASD
//_________________|____________
//    1	2	3	C      |  1	2	3	4
//    4	5	6	D      |  Q	W	E	R
//    7	8	9	E      |  A	S	D	F
//    A	0	B	F      |  Z	X	C	V
bool process_events(chip8_t *chip8) {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_EVENT_QUIT) {
      return false;
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
      switch (event.key.key) {
      case SDLK_1:
        chip8->keys[0x1] = 1;
        break;
      case SDLK_2:
        chip8->keys[0x2] = 1;
        break;
      case SDLK_3:
        chip8->keys[0x3] = 1;
        break;
      case SDLK_4:
        chip8->keys[0xC] = 1;
        break;
      case SDLK_Q:
        chip8->keys[0x4] = 1;
        break;
      case SDLK_W:
        chip8->keys[0x5] = 1;
        break;
      case SDLK_E:
        chip8->keys[0x6] = 1;
        break;
      case SDLK_R:
        chip8->keys[0xD] = 1;
        break;
      case SDLK_A:
        chip8->keys[0x7] = 1;
        break;
      case SDLK_S:
        chip8->keys[0x8] = 1;
        break;
      case SDLK_D:
        chip8->keys[0x9] = 1;
        break;
      case SDLK_F:
        chip8->keys[0xE] = 1;
        break;
      case SDLK_Z:
        chip8->keys[0xA] = 1;
        break;
      case SDLK_X:
        chip8->keys[0x0] = 1;
        break;
      case SDLK_C:
        chip8->keys[0xB] = 1;
        break;
      case SDLK_V:
        chip8->keys[0xF] = 1;
        break;
      }
    } else if (event.type == SDL_EVENT_KEY_UP) {
      switch (event.key.key) {
      case SDLK_1:
        chip8->keys[0x1] = 0;
        break;
      case SDLK_2:
        chip8->keys[0x2] = 0;
        break;
      case SDLK_3:
        chip8->keys[0x3] = 0;
        break;
      case SDLK_4:
        chip8->keys[0xC] = 0;
        break;
      case SDLK_Q:
        chip8->keys[0x4] = 0;
        break;
      case SDLK_W:
        chip8->keys[0x5] = 0;
        break;
      case SDLK_E:
        chip8->keys[0x6] = 0;
        break;
      case SDLK_R:
        chip8->keys[0xD] = 0;
        break;
      case SDLK_A:
        chip8->keys[0x7] = 0;
        break;
      case SDLK_S:
        chip8->keys[0x8] = 0;
        break;
      case SDLK_D:
        chip8->keys[0x9] = 0;
        break;
      case SDLK_F:
        chip8->keys[0xE] = 0;
        break;
      case SDLK_Z:
        chip8->keys[0xA] = 0;
        break;
      case SDLK_X:
        chip8->keys[0x0] = 0;
        break;
      case SDLK_C:
        chip8->keys[0xB] = 0;
        break;
      case SDLK_V:
        chip8->keys[0xF] = 0;
        break;
      }
    }
  }
  return true;
}

void render(const chip8_t *chip8, sdl_t *sdl) {
  SDL_FRect rect = {.x = 0, .y = 0, .h = WINDOW_SCALE, .w = WINDOW_SCALE};
  SDL_SetRenderDrawColor(sdl->renderer, 0x00, 0x00, 0x00, SDL_ALPHA_OPAQUE);
  SDL_RenderClear(sdl->renderer);

  SDL_SetRenderDrawColor(sdl->renderer, 0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE);
  for (size_t y = 0; y < WINDOW_HEIGHT; y++) {
    for (size_t x = 0; x < WINDOW_WIDTH; x++) {
      int i = WINDOW_WIDTH * y + x;
      if (chip8->display[i]) {
        rect.x = x * WINDOW_SCALE;
        rect.y = y * WINDOW_SCALE;
        SDL_RenderFillRect(sdl->renderer, &rect);
      }
    }
  }
  SDL_RenderPresent(sdl->renderer);
}

void clean_up_backend(sdl_t *sdl) {
  SDL_DestroyWindow(sdl->window);
  SDL_DestroyRenderer(sdl->renderer);
  SDL_Quit();
}
