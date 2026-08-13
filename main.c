#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 320
#define HEIGHT 200

// unit32 becuse it garuntees 32 bit integer i.e. 4 bytes integer
uint32_t framebuffer[WIDTH * HEIGHT];

void put_pixel(uint16_t x, uint16_t y, uint32_t color) {
  if (x >= 320)
    return;
  if (y >= 200)
    return;
  framebuffer[WIDTH * y + x] = color;
}

int main(void) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL Init failed %s !!", SDL_GetError());
    return EXIT_FAILURE;
  }

  // INIT window, renderer, texture
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;

  SDL_Event event;

  window = SDL_CreateWindow("SDL Framebuffer", WIDTH * 4, HEIGHT * 4, 0);
  renderer = SDL_CreateRenderer(window, NULL);
  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888,
                              SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

  uint8_t is_running = 1;
  uint32_t color;
  // Dispaly window and renderer
  while (is_running) {
    // start time
    uint64_t start = SDL_GetPerformanceCounter();

    // Poll all events and take actions based on the event
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        is_running = 0;
      }
    }

    // Update the framebuffer
    // eg: x = 20 and 50 column
    // 20th row  framebuffer[WIDTH * 20 + 200 / 4] = 0xFF0000;
    // Red - 0xFF0000, Green - 0x00FF00, Blue - 0x0000FF

    color = 0x00FF00;
    put_pixel(20, SDL_rand(200), color);

    // Bind the framebuffer with the texture
    SDL_UpdateTexture(texture, NULL, framebuffer, WIDTH * sizeof(uint32_t));

    SDL_RenderClear(renderer);

    // Render the Texture
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    // end time
    uint64_t end = SDL_GetPerformanceCounter();
  }

  // Destroy resources
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  SDL_Quit();

  printf("Hello, SDL include is working\n");
  return EXIT_SUCCESS;
}
