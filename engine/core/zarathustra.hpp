#include "SDL_video.h"
#ifndef ZARATRHUSTRA
#include <SDL2/SDL.h>

namespace Zarathustra {
namespace core {
bool initSDL();
void cleanUP();

extern SDL_Window *window;
extern SDL_GLContext glContext;
} // namespace core
} // namespace Zarathustra
#endif // !ZARATRHUSTRA
