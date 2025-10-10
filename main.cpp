#include "SDL_events.h"
#include "SDL_video.h"
#include "engine/core/zarathustra.hpp"
#include "engine/gui/imgui_layer.hpp"
#include "engine/rendering/rendering.hpp"
#include "libs/imgui/backends/imgui_impl_sdl2.h"
#include "libs/imgui/imgui.h"
#include <exception>
#include <iostream>

namespace z = Zarathustra;

int main() {
  if (!z::core::initSDL()) {
    return -1;
  }

  try {
    z::render::init();
  } catch (const std::exception &e) {
    std::cerr << "Render Init Failed: " << e.what() << std::endl;
    z::core::cleanUP();
    return -1;
  }

  z::gui::init(z::core::window, z::core::glContext);

  bool running = true;
  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      ImGui_ImplSDL2_ProcessEvent(&event);
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }

    z::gui::beginFrame();

    // ⬇️ Your ImGui GUI code here
    ImGui::Begin("Hello World");
    ImGui::Text("ImGui is working!");
    ImGui::End();

    // ⬇️ Your rendering code here
    z::render::draw();

    // ⬇️ Finalize GUI and render it
    z::gui::endFrame();

    SDL_GL_SwapWindow(z::core::window);
  }

  z::gui::shutdown();
  z::core::cleanUP();
}
