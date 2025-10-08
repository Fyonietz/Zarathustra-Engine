#include "zarathustra.hpp"
#include "SDL.h"
#include "SDL_error.h"
#include "SDL_video.h"
#include <iostream>

namespace Zarathustra {
namespace core {
SDL_Window *window = nullptr;
SDL_GLContext glContext = nullptr;
bool initSDL() {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::cerr << "SDL Error: " << SDL_GetError() << std::endl;
    return false;
  }
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  window = SDL_CreateWindow("Zarathustra", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, 600, 800,
                            SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);
  if (!window) {
    std::cerr << "Failed Create Window" << SDL_GetError() << std::endl;
    return false;
  }
  glContext = SDL_GL_CreateContext(window);
  if (!glContext) {
    std::cerr << "SDL_GL_CreateContext failed: " << SDL_GetError() << "\n";
    return false;
  }

  return true;
} // init SDL;
void cleanUP() {
  if (glContext)
    SDL_GL_DeleteContext(glContext);
  if (window)
    SDL_DestroyWindow(window);
  SDL_Quit();
} // CleanUP;
} // namespace core
} // namespace Zarathustra
