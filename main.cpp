#include "libs/imgui/imgui-SFML.h"
#include "libs/imgui/imgui.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/RenderTexture.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>

int main() {
  sf::RenderWindow window(sf::VideoMode({640, 480}), "ImGui + SFML = <3");
  window.setFramerateLimit(60);

  // Initialize with loadDefaultFont = false if you want to load custom fonts
  if (!ImGui::SFML::Init(window, false)) {
    std::cerr << "Failed to initialize ImGui-SFML" << std::endl;
    return -1;
  }

  // Load a custom font (optional)
  ImGuiIO &io = ImGui::GetIO();
  // io.Fonts->AddFontFromFileTTF("path/to/font.ttf", 16.0f);

  // If not loading custom font, at least add the default
  io.Fonts->AddFontDefault();

  // Update font texture after adding fonts
  if (!ImGui::SFML::UpdateFontTexture()) {
    std::cerr << "Failed to update font texture" << std::endl;
    ImGui::SFML::Shutdown();
    return -1;
  }

  sf::CircleShape shape(100.f);
  shape.setFillColor(sf::Color::Green);
  sf::Clock deltaClock;

  unsigned int rt_x = 200;
  unsigned int rt_y = 150;
  sf::RenderTexture rt({rt_x, rt_y});

  while (window.isOpen()) {
    while (const auto event = window.pollEvent()) {
      ImGui::SFML::ProcessEvent(window, *event);
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    ImGui::SFML::Update(window, deltaClock.restart());

    rt.clear(sf::Color::Red);
    rt.draw(shape);
    rt.display();
    ImGui::Begin("Viewport");

    // 1. Get window size
    ImVec2 size = ImGui::GetWindowSize();

    // 2. Resize render texture if needed
    sf::Vector2u newSize{static_cast<unsigned>(size.x),
                         static_cast<unsigned>(size.y)};

    if (rt.getSize() != newSize && newSize.x > 0 && newSize.y > 0) {
      rt = sf::RenderTexture(newSize); // SFML 3
    }

    // 3. Draw into render texture
    rt.clear(sf::Color::Red);
    rt.draw(shape); // your scene here
    rt.display();

    // 4. Show it in ImGui
    ImGui::Image(rt);

    ImGui::End();
    window.clear();
    window.draw(shape);
    ImGui::SFML::Render(window);
    window.display();
  }

  ImGui::SFML::Shutdown();
  return 0;
}
