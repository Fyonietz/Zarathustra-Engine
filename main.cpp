#include "libs/imgui/imgui-SFML.h"
#include "libs/imgui/imgui.h"
#include <SFML/Graphics/CircleShape.hpp>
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

  while (window.isOpen()) {
    while (const auto event = window.pollEvent()) {
      ImGui::SFML::ProcessEvent(window, *event);
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    ImGui::SFML::Update(window, deltaClock.restart());

    ImGui::ShowDemoWindow();

    ImGui::Begin("Hello, world!");
    ImGui::Button("Look at this pretty button");
    ImGui::End();

    window.clear();
    window.draw(shape);
    ImGui::SFML::Render(window);
    window.display();
  }

  ImGui::SFML::Shutdown();
  return 0;
}
