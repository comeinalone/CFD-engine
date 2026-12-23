# Read the wake from the inside out

Start by pausing the viewer. Select a fluid site upstream, then one
immediately behind the disk. Predict which has smaller horizontal speed.
Use V and the inspector to check. A negative horizontal component reveals
recirculation even when the speed heatmap looks similar.

1. **[flow.hpp](src/flow.hpp) — directions and storage.** Sketch the nine
   directions. Follow direction 5 from (10,20) to (11,19). If that target
   is solid, find its opposite, 7. Check that all weights add to one.
2. **[flow.cpp](src/flow.cpp) — moments.** Imagine moving 0.01 from west
   to east at unit density. Mass stays fixed. Removing westward momentum
   adds 0.01 and adding eastward momentum adds another 0.01. Predict
   u = 0.02 and v = 0. Compare with the weighted sums in moments().
3. **Equilibrium and collision.** Start at rest with density one. All
   velocity terms vanish, leaving the weights. For a moving site, take
   the dot product with one direction, square it, then evaluate equilibrium.
   At the default τ, a discrepancy f_eq − f = 0.001 gives a change of
   about 0.001914. The population crosses equilibrium. This over-relaxation
   is expected for τ below one.
4. **Streaming and boundaries.** Trace step() for one eastward population.
   Press N. The selected cell receives its next eastward value from the
   west. Explain why adding the displayed delta to the old local value
   generally fails to predict the new local value.
5. **[tests/check.cpp](tests/check.cpp) — evidence.** Run the headless
   suite. Explain why a perturbed corner is a stronger test of transport
   than a uniform field. Predict what a wall changes about momentum.
6. **[main.cpp](src/main.cpp), [view.hpp](src/view.hpp) and
   [view.cpp](src/view.cpp) — experiments.** Compare the default wake
   with ν = 0.025 at the same inlet speed. Reset each case and compare at
   step 8000. Re falls to 35.2. Does the alternating pattern persist?
   Distinguish changing steps per frame from changing viscosity.

For your independent version, close the reference source and reconstruct
one node from the equations. Compare its moments and equilibrium with
hand calculations before attempting a grid.
