#include "rendering.hpp"
#include "SDL_video.h"
#include <GL/glew.h>
#include <stdexcept>

namespace Zarathustra {
namespace render {
void init() {
  glewExperimental = GL_TRUE;
  GLenum err = glewInit();
  if (err != GLEW_OK) {
    throw std::runtime_error("GLEW Failed To Init");
  }
} // Init
void draw() {
  glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
} // draw
} // Namespace render
namespace view {
void init(viewData &view, SDL_Window *window) {
  view.window = window;

  SDL_GetWindowSize(window, &view.width, &view.height);
  glViewport(0, 0, view.width, view.height);
}
void onResize(viewData &view, int width, int height) {
  view.width = width;
  view.height = height;
  glViewport(0, 0, width, height);
}
void Render(viewData &view, SDL_Window *window);
void cleanup(viewData &view);

} // namespace view
} // Namespace Zarathustra
