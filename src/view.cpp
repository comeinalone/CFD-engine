#include "view.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
using namespace lbm;
namespace {
constexpr Color background{10, 16, 25, 255}, panel{19, 29, 43, 255},
    ink{229, 239, 248, 255}, muted{153, 176, 199, 255},
    accent{77, 225, 200, 255};

// Linear interpolation between sampled viridis or diverging color stops.
Color palette(double fraction, bool signedField) {
  static constexpr Color speed[] = {{68, 1, 84, 255},
                                    {59, 82, 139, 255},
                                    {33, 145, 140, 255},
                                    {94, 201, 98, 255},
                                    {253, 231, 37, 255}};
  static constexpr Color diverging[] = {{109, 232, 255, 255},
                                        {40, 110, 195, 255},
                                        {19, 27, 48, 255},
                                        {202, 77, 53, 255},
                                        {255, 218, 128, 255}};
  auto stops = signedField ? diverging : speed;
  double position = 4 * std::clamp(fraction, 0., 1.);
  int i = std::min(3, int(position));
  return ColorLerp(stops[i], stops[i + 1], float(position - i));
}

// Show signed curl in screen coordinates (clockwise positive). Use a
// one-sided difference at open ends and wrap vertical neighbors.
double curl(const std::vector<State> &field, int x, int y) {
  int lo = std::max(0, x - 1), hi = std::min(Flow::width - 1, x + 1);
  double dvdx =
      (field[Flow::index(hi, y)].v - field[Flow::index(lo, y)].v) / (hi - lo);
  double dudy =
      (field[Flow::index(x, (y + 1) % Flow::height)].u -
       field[Flow::index(x, (y + Flow::height - 1) % Flow::height)].u) /
      2;
  return dvdx - dudy;
}

// Render one texel per node and sample velocity arrows every ten sites.
void drawField(const Flow &flow, const Controls &ui, Texture2D texture) {
  std::vector<State> field(flow.cells.size());
  std::vector<Color> pixels(field.size());
  for (size_t k = 0; k < field.size(); ++k)
    field[k] = moments(flow.cells[k]);
  for (int y = 0; y < flow.height; ++y)
    for (int x = 0; x < flow.width; ++x) {
      int k = flow.index(x, y);
      State s = field[k];
      double value = ui.field == 0   ? std::hypot(s.u, s.v) / .12
                     : ui.field == 1 ? .5 + curl(field, x, y) / .024
                                     : .5 + (s.rho - 1) / .02;
      pixels[k] = flow.solid[k] ? RAYWHITE : palette(value, ui.field != 0);
    }
  UpdateTexture(texture, pixels.data());
  DrawTextureEx(texture, {left, top}, 0, scale, WHITE);
  if (ui.vectors)
    for (int y = 5; y < flow.height; y += 10)
      for (int x = 5; x < flow.width; x += 10) {
        State s = field[flow.index(x, y)];
        Vector2 a{float(left + scale * x + 1), float(top + scale * y + 1)};
        Vector2 d{float(200 * s.u), float(200 * s.v)};
        Vector2 b{a.x + d.x, a.y + d.y};
        DrawLineEx(a, b, 1.5, WHITE);
        for (int sign : {-1, 1})
          DrawLineEx(b,
                     {b.x - .3f * d.x + sign * .2f * d.y,
                      b.y - .3f * d.y - sign * .2f * d.x},
                     1.5, WHITE);
      }
  int x = left + scale * ui.x + 1, y = top + scale * ui.y + 1;
  DrawCircleLines(x, y, 7, BLACK);
  DrawCircleLines(x, y, 6, WHITE);
}

// Compare pre-collision populations with equilibrium and the local BGK change.
void inspector(const Flow &flow, const Controls &ui) {
  int k = flow.index(ui.x, ui.y);
  DrawRectangle(910, 24, 346, 712, panel);
  DrawText("CELL INSPECTOR", 930, 46, 20, accent);
  DrawText(TextFormat("(%d, %d)   %s", ui.x, ui.y,
                      flow.solid[k] ? "SOLID" : "FLUID"),
           930, 80, 20, ink);
  for (int i = 8; i >= 0; --i) {
    int x = 1083 + dx[i] * 58, y = 202 + dy[i] * 48;
    DrawLine(1083, 202, x, y, muted);
    DrawCircle(x, y, 17, background);
    DrawText(TextFormat("%d", i), x - 5, y - 10, 20, accent);
  }
  if (flow.solid[k]) {
    DrawText("No fluid inside a solid", 930, 310, 20, ink);
    DrawText("Links reflect at its surface.", 930, 344, 18, muted);
    return;
  }
  auto &f = flow.cells[k];
  auto s = moments(f);
  auto eq = equilibrium(s);
  auto change = collisionChange(f, s, flow.viscosity);
  DrawText(TextFormat("rho   %.7f", s.rho), 930, 295, 20, ink);
  DrawText(TextFormat("ux    %+.7f", s.u), 930, 322, 20, ink);
  DrawText(TextFormat("uy    %+.7f", s.v), 930, 349, 20, ink);
  DrawText("i", 930, 397, 18, muted);
  DrawText("f", 961, 397, 18, muted);
  DrawText("f eq", 1056, 397, 18, muted);
  DrawText("delta f", 1150, 397, 18, muted);
  for (int i = 0; i < 9; ++i) {
    int y = 431 + 29 * i;
    DrawText(TextFormat("%d", i), 930, y, 16, accent);
    DrawText(TextFormat("%.6f", f[i]), 961, y, 16, ink);
    DrawText(TextFormat("%.6f", eq[i]), 1056, y, 16, ink);
    DrawText(TextFormat("%+.2e", change[i]), 1150, y, 16, ink);
  }
  DrawText("delta f = (f eq - f) / tau", 930, 703, 16, muted);
}
} // namespace

// Fixed scales make colors comparable across frames and parameter changes.
void render(const Flow &flow, const Controls &ui, Texture2D texture) {
  ClearBackground(background);
  DrawText("WAKE LAB", left, 26, 34, ink);
  DrawText("D2Q9  /  BGK", 240, 36, 20, muted);
  DrawText(ui.paused ? "PAUSED" : "RUNNING", 485, 36, 18, accent);
  DrawText(TextFormat("t %lld    %d steps/frame", flow.time, ui.steps), 606, 36,
           18, ink);
  const char *names[] = {"1   Speed", "2   Vorticity", "3   Density"};
  for (int i = 0; i < 3; ++i)
    DrawText(names[i], left + 163 * i, 93, 20, i == ui.field ? accent : muted);
  DrawText(ui.vectors ? "V   Vectors on" : "V   Vectors off", 540, 93, 20,
           muted);
  DrawText(TextFormat("Re D  %.1f", flow.reynolds()), 750, 93, 20, accent);
  if (!ui.error.empty()) {
    DrawText(ui.error.c_str(), left, 240, 24, ORANGE);
    DrawText("Simulation stopped. Press R to reset.", left, 286, 20, ink);
    return;
  }
  drawField(flow, ui, texture);
  inspector(flow, ui);
  const char *low[] = {"0", "-0.012", "0.990"};
  const char *high[] = {"0.12", "+0.012", "1.010"};
  DrawText(low[ui.field], left, 521, 18, ink);
  DrawText(high[ui.field], 390, 521, 18, ink);
  for (int i = 0; i < 260; ++i)
    DrawLine(110 + i, 523, 110 + i, 535, palette(i / 259., ui.field != 0));
  DrawText("Lattice units   /   +y down", 610, 521, 18, muted);
  DrawRectangle(left, 562, 864, 174, panel);
  DrawText(TextFormat("A / D    Inlet %.3f", flow.inlet), 44, 583, 20, ink);
  DrawText(TextFormat("J / L    Viscosity %.4f", flow.viscosity), 345, 583, 20,
           ink);
  DrawText(TextFormat("Mach %.3f", std::sqrt(3.) * flow.inlet), 720, 583, 20,
           accent);
  DrawText("Space   Pause      N   Step      R   Reset      Up / Down   Speed",
           44, 635, 20, muted);
  DrawText("Left   Inspect      Right   Draw      Shift + Right   Erase", 44,
           684, 20, muted);
}
