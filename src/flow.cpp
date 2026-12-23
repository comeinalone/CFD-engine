#include "flow.hpp"
#include <cmath>
#include <stdexcept>

namespace lbm {
// Zeroth and first moments: rho=sum(f), rho*u=sum(f*c).
State moments(const Node &f) {
  State s{0, 0, 0};
  for (int i = 0; i < 9; ++i) {
    s.rho += f[i];
    s.u += dx[i] * f[i];
    s.v += dy[i] * f[i];
  }
  if (s.rho > 0) {
    s.u /= s.rho;
    s.v /= s.rho;
  }
  return s;
}

// Guard the educational low-speed regime, including NaN and infinity.
void validate(State s) {
  if (!(s.rho > .7 && s.rho < 1.3 && s.u * s.u + s.v * s.v < .2 * .2))
    throw std::runtime_error("Unsafe density or speed");
}

// Second-order expansion with lattice sound speed squared = 1/3.
Node equilibrium(State s) {
  Node result{};
  double speed2 = s.u * s.u + s.v * s.v;
  for (int i = 0; i < 9; ++i) {
    double projection = dx[i] * s.u + dy[i] * s.v;
    result[i] =
        weight[i] * s.rho *
        (1 + 3 * projection + 4.5 * projection * projection - 1.5 * speed2);
  }
  return result;
}

// BGK increment: delta f = (f_eq - f)/tau, nu=(tau-0.5)/3.
Node collisionChange(const Node &f, State s, double viscosity) {
  auto change = equilibrium(s);
  double tau = .5 + 3 * viscosity;
  for (int i = 0; i < 9; ++i)
    change[i] = (change[i] - f[i]) / tau;
  return change;
}

// Allocate two independent population fields and a stationary solid mask.
Flow::Flow()
    : cells(width * height), solid(width * height), next(width * height) {
  reset();
}

// Seed a small transverse disturbance to break perfect wake symmetry.
void Flow::reset() {
  time = 0;
  for (int y = 0; y < height; ++y)
    for (int x = 0; x < width; ++x) {
      int k = index(x, y);
      double a = x - 63.5, b = y - 59.5;
      solid[k] = !periodic && a * a + b * b < diameter * diameter / 4;
      double seed =
          periodic
              ? 0
              : .05 * inlet * std::exp(-((a - 18) * (a - 18) + b * b) / 100);
      cells[k] = solid[k] ? weight : equilibrium({1, inlet, seed});
    }
}

// Changing geometry replaces the site's fluid, so edits can change mass.
void Flow::paint(int x, int y, bool wall) {
  if (x < 2 || x >= width - 2 || y < 0 || y >= height)
    return;
  int k = index(x, y);
  if (solid[k] != wall) {
    solid[k] = wall;
    cells[k] = weight;
  }
}

// Non-equilibrium extrapolation. Impose the desired moments at the ends
// while copying the adjacent interior stress: f_b = eq_b + (f_in - eq_in).
void Flow::openEnds() {
  for (int y = 0; y < height; ++y) {
    for (int x : {0, width - 1}) {
      const auto &interior = next[index(x == 0 ? 1 : width - 2, y)];
      State s = moments(interior);
      validate(s);
      auto local = equilibrium(s);
      State boundary = x == 0 ? State{s.rho, inlet, 0} : State{1, s.u, s.v};
      auto prescribed = equilibrium(boundary);
      for (int i = 0; i < 9; ++i)
        next[index(x, y)][i] = prescribed[i] + (interior[i] - local[i]);
    }
  }
}

// Push post-collision populations into the other buffer. Every fluid slot
// has one writer: a neighbor, reflection at a solid link, or an open end.
void Flow::step() {
  if (!(viscosity > 0 && std::isfinite(viscosity) && inlet >= 0 &&
        inlet <= .08))
    throw std::runtime_error("Invalid controls");
  for (int y = 0; y < height; ++y)
    for (int x = 0; x < width; ++x) {
      int k = index(x, y);
      if (solid[k]) {
        next[k] = weight;
        continue;
      }
      const auto &f = cells[k];
      State s = moments(f);
      validate(s);
      auto change = collisionChange(f, s, viscosity);
      for (int i = 0; i < 9; ++i) {
        int targetX = x + dx[i];
        if (targetX < 0 || targetX >= width) {
          if (!periodic)
            continue;
          targetX = (targetX + width) % width;
        }
        int targetY = (y + dy[i] + height) % height;
        int target = index(targetX, targetY);
        double outgoing = f[i] + change[i];
        if (solid[target])
          next[k][opposite[i]] = outgoing; // halfway bounce-back
        else
          next[target][i] = outgoing;
      }
    }
  if (!periodic)
    openEnds();
  cells.swap(next);
  ++time;
}
} // namespace lbm
