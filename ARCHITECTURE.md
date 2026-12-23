# Architecture and physical assumptions

CMake builds a graphics-independent `flow` library. Both `check_flow`
and `wake` link it. Only the viewer links raylib.

## One lattice tick

1. In [flow.hpp](src/flow.hpp), each node stores nine doubles. The index
   is y × 288 + x. Positive x points right and positive y down. Time and
   lattice spacing both have unit increments. The solid mask is separate.
2. In [flow.cpp](src/flow.cpp), recover density and momentum from the
   current populations. Reject density outside (0.7, 1.3) or speed at
   least 0.2. These conservative guardrails catch non-finite moments and
   extreme excursions. They cannot guarantee physical accuracy.
3. Compute local equilibrium and add the BGK increment. Relaxation time
   τ = 0.5 + 3ν controls how rapidly shear stresses relax.
4. Push each result one link into the next buffer. A solid link returns
   its population to the opposite slot of the source site. This models
   a stationary no-slip surface halfway along the link. Solid storage
   contains placeholders and is excluded from fluid diagnostics.
5. Wrap vertically. In periodic tests also wrap horizontally. In tunnel
   mode overwrite both end columns after streaming. Use the neighbor's
   density at the velocity inlet and its velocity at the density outlet.
   Copy its non-equilibrium contribution to retain local stress.
   The fixed outlet density sets pressure through p = ρ/3. Swap buffers.

A periodic fluid conserves mass and momentum. Walls exchange momentum.
Open ends exchange both mass and momentum. Editing a mask removes fluid
or creates resting fluid. Compare conservation only with fixed geometry.

## Reference case

The 288 × 120 grid contains a diameter-16 disk centered at (63.5,59.5).
A localized initial transverse velocity of peak amplitude 0.05 U breaks
symmetry. There is no oscillatory forcing. With U = 0.055 and ν = 0.0075,
Re = UD/ν ≈ 117.3, τ = 0.5225 and inlet Mach = U√3 ≈ 0.095.
Local speeds may be higher. The displayed Reynolds number always uses
the original diameter, even after editing.

Periodic edges represent a repeating row of cylinders. Finite resolution,
the stair-stepped disk and reflections from the approximate outlet can
bias wake measurements. Avoid treating this domain as an isolated
cylinder in unbounded flow.

## Frame and diagnostics

[main.cpp](src/main.cpp) applies input, advances whole ticks and checks
the resulting moments before rendering. A guard failure stops advancement
until reset. Frame rate affects elapsed viewing time only.
[view.cpp](src/view.cpp) reconstructs fields, colors one texel per site
and scales the texture with bilinear filtering. Curl uses centered
differences with one-sided x derivatives at the ends. Zero velocity in
solid placeholders makes near-wall curl qualitative. Read the inspector
for actual node values. Its delta is the proposed local collision change,
before streaming or boundary reconstruction.
