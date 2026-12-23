#include "flow.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace lbm;

// Keep checks active even in Release builds.
void require(bool ok, const char *label) {
  if (!ok)
    throw std::runtime_error(label);
}

// Sum populations directly so the conservation check is independent of
// moments().
std::array<long double, 3> totals(const Flow &flow) {
  std::array<long double, 3> result{};
  for (size_t k = 0; k < flow.cells.size(); ++k)
    if (!flow.solid[k])
      for (int i = 0; i < 9; ++i) {
        double value = flow.cells[k][i];
        result[0] += value;
        result[1] += dx[i] * value;
        result[2] += dy[i] * value;
      }
  return result;
}

// Both rest and oblique equilibrium should be fixed points on a torus.
void uniform(State expected) {
  Flow f;
  f.periodic = true;
  f.reset();
  Node initial = equilibrium(expected);
  std::fill(f.cells.begin(), f.cells.end(), initial);
  for (int n = 0; n < 100; ++n)
    f.step();
  double error = 0;
  for (auto &node : f.cells) {
    auto s = moments(node);
    validate(s);
    error = std::max({error, std::abs(s.rho - expected.rho),
                      std::abs(s.u - expected.u), std::abs(s.v - expected.v)});
    for (int i = 0; i < 9; ++i)
      error = std::max(error, std::abs(node[i] - initial[i]));
  }
  std::cout << "Uniform max error " << error << '\n';
  require(error < 1e-12, "uniform drift");
}

// Perturb a corner to exercise wrapping. Walls can exchange momentum.
void conservation(bool wall) {
  Flow f;
  f.periodic = true;
  f.reset();
  f.cells[0][6] += .002;
  if (wall)
    f.paint(10, 0, true);
  auto before = totals(f);
  for (int n = 0; n < 100; ++n)
    f.step();
  auto after = totals(f);
  for (int i = 0; i < (wall ? 1 : 3); ++i) {
    auto drift = std::abs(after[i] - before[i]) / before[0];
    std::cout << "wall=" << wall << " moment " << i << " drift / mass " << drift
              << '\n';
    require(drift < 1e-12, "conservation");
  }
}

// In a channel the end conditions replace global conservation constraints.
void channel() {
  Flow f;
  for (int n = 0; n < 800; ++n)
    f.step();
  for (int y = 0; y < f.height; ++y) {
    auto left = moments(f.cells[f.index(0, y)]);
    auto right = moments(f.cells[f.index(f.width - 1, y)]);
    require(std::abs(left.u - f.inlet) < 1e-12 && std::abs(left.v) < 1e-12 &&
                std::abs(right.rho - 1) < 1e-12,
            "open ends");
  }
  for (auto &node : f.cells)
    validate(moments(node));
}

// Inject invalid data to verify the guard trips before another update.
void instability() {
  Flow f;
  for (double bad : {std::numeric_limits<double>::quiet_NaN(),
                     std::numeric_limits<double>::infinity(), 2.0}) {
    f.cells[0][0] = bad;
    try {
      f.step();
    } catch (const std::runtime_error &) {
      continue;
    }
    throw std::runtime_error("missed instability");
  }
}

// Optional long experiment: sample transverse velocity behind the cylinder.
int main(int argc, char **) {
  if (argc > 1) {
    Flow f;
    for (int i = 1; i <= 16000; ++i) {
      f.step();
      if (i % 200 == 0)
        std::cout << i << " " << moments(f.cells[f.index(120, 60)]).v << '\n';
    }
    return 0;
  }
  uniform({});
  uniform({1.01, .04, -.02});
  conservation(false);
  conservation(true);
  channel();
  instability();
}
