#include "SDL_events.h"
#include "SDL_video.h"
#include "engine/core/zarathustra.hpp"
#include "engine/rendering/rendering.hpp"
#include <exception>

#include <SDL2/SDL.h>
#include <iostream>

namespace z = Zarathustra;
int main() {
  if (!z::core::initSDL()) {
    return -1;
  }
  try {
    z::render::init();
  } catch (std::exception &e) {
    std::cerr << "Render Init Failed: " << e.what() << std::endl;
    z::core::cleanUP();
    return -1;
  }
  bool running = true;
  SDL_Event event;
  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }
    z::render::draw();
    SDL_GL_SwapWindow(z::core::window);
  }
  z::core::cleanUP();
}
