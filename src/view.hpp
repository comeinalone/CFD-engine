#pragma once
#include "flow.hpp"
#include <raylib.h>
#include <string>
struct Controls {
  int field = 1, steps = 8, x = 85, y = 60;
  bool paused = false, vectors = false;
  std::string error;
};
inline constexpr int left = 24, top = 138, scale = 3;
void render(const lbm::Flow &flow, const Controls &ui, Texture2D texture);
