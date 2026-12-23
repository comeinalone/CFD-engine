#pragma once
#include <array>
#include <vector>

namespace lbm {
// Lattice units, +y downward like screen coordinates. Rest,
// E,N,W,S,NE,NW,SW,SE.
using Node = std::array<double, 9>;
inline constexpr int dx[] = {0, 1, 0, -1, 0, 1, -1, -1, 1};
inline constexpr int dy[] = {0, 0, -1, 0, 1, -1, -1, 1, 1};
inline constexpr int opposite[] = {0, 3, 4, 1, 2, 7, 8, 5, 6};
inline constexpr Node weight = {4. / 9,  1. / 9,  1. / 9,  1. / 9, 1. / 9,
                                1. / 36, 1. / 36, 1. / 36, 1. / 36};
struct State {
  double rho = 1, u = 0, v = 0;
};
Node equilibrium(State s);
State moments(const Node &f);
Node collisionChange(const Node &f, State s, double viscosity);
void validate(State s);

struct Flow {
  static constexpr int width = 288, height = 120, diameter = 16;
  double inlet = .055, viscosity = .0075;
  bool periodic = false;
  long long time = 0;
  std::vector<Node> cells;
  std::vector<unsigned char> solid;
  Flow();
  // Row-major position of a lattice site.
  static int index(int x, int y) { return y * width + x; }
  // Ratio of inertial to viscous effects based on the original cylinder.
  double reynolds() const { return inlet * diameter / viscosity; }
  void reset();
  void paint(int x, int y, bool wall);
  void step();

private:
  std::vector<Node> next;
  void openEnds();
};
} // namespace lbm
