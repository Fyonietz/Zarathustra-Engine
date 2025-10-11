#pragma once

#include "imgui_impl_sdl2.h"
namespace Zarathustra {
namespace render {
void init();
void draw();
} // namespace render
struct viewData {
  SDL_Window *window;
  int width;
  int height;
};
namespace view {
void init(viewData &view, SDL_Window *window);
void onResize(viewData &view, int width, int height);
void Render(viewData &view, SDL_Window *window);
void cleanup(viewData &view);
} // namespace view
} // namespace Zarathustra
