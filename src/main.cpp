#include "view.hpp"
#include <algorithm>
#include <stdexcept>

// Handle edits in lattice coordinates. Parameter changes affect future steps.
void input(lbm::Flow &flow, Controls &ui) {
  if (IsKeyPressed(KEY_SPACE))
    ui.paused = !ui.paused;
  if (IsKeyPressed(KEY_R)) {
    flow.reset();
    ui.error.clear();
  }
  for (int i = 0; i < 3; ++i)
    if (IsKeyPressed(KEY_ONE + i))
      ui.field = i;
  if (IsKeyPressed(KEY_V))
    ui.vectors = !ui.vectors;
  if (IsKeyPressed(KEY_UP))
    ui.steps = std::min(64, 2 * ui.steps);
  if (IsKeyPressed(KEY_DOWN))
    ui.steps = std::max(1, ui.steps / 2);
  auto adjustment = [](int lower, int raise) {
    return int(IsKeyPressed(raise)) - int(IsKeyPressed(lower));
  };
  flow.inlet =
      std::clamp(flow.inlet + .005 * adjustment(KEY_A, KEY_D), 0., .065);
  flow.viscosity =
      std::clamp(flow.viscosity + .0005 * adjustment(KEY_J, KEY_L), .006, .04);
  int mx = GetMouseX() - left, my = GetMouseY() - top;
  if (mx < 0 || my < 0 || mx >= scale * flow.width || my >= scale * flow.height)
    return;
  int x = mx / scale, y = my / scale;
  if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
    ui.x = x;
    ui.y = y;
  }
  if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
    bool wall = !IsKeyDown(KEY_LEFT_SHIFT);
    for (int j = -3; j <= 3; ++j)
      for (int i = -3; i <= 3; ++i)
        if (i * i + j * j <= 9)
          flow.paint(x + i, y + j, wall);
  }
}

// Advance an integer number of lattice ticks per frame, independent of wall
// time.
int main() {
  lbm::Flow flow;
  Controls ui;
  InitWindow(1280, 760, "Wake Lab | D2Q9");
  SetTargetFPS(60);
  Image image = GenImageColor(flow.width, flow.height, BLACK);
  Texture2D texture = LoadTextureFromImage(image);
  UnloadImage(image);
  SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
  while (!WindowShouldClose()) {
    input(flow, ui);
    bool single = IsKeyPressed(KEY_N);
    if (single)
      ui.paused = true;
    try {
      if (ui.error.empty()) {
        int ticks = single ? 1 : (ui.paused ? 0 : ui.steps);
        for (int i = 0; i < ticks; ++i)
          flow.step();
        for (auto &node : flow.cells)
          lbm::validate(lbm::moments(node));
      }
    } catch (const std::runtime_error &e) {
      ui.error = e.what();
    }
    if (!ui.error.empty())
      ui.paused = true;
    BeginDrawing();
    render(flow, ui, texture);
    EndDrawing();
  }
  UnloadTexture(texture);
  CloseWindow();
}
