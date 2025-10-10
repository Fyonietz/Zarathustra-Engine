#pragma once
#include <SDL2/SDL.h>

namespace Zarathustra::gui {

void init(SDL_Window *window, SDL_GLContext context);
void beginFrame();
void endFrame();
void shutdown();

} // namespace Zarathustra::gui
