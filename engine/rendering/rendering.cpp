#include "rendering.hpp"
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
} // Namespace Zarathustra
