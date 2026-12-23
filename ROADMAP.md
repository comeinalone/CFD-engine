# From D2Q9 to a virtual wind tunnel

## Visualization-first reference prototype

- [x] Build the C++20 and raylib tunnel with editable geometry and live controls.
- [x] Expose speed, curl, density, vectors and a D2Q9 collision inspector.
- [x] Test periodic invariants and open ends, render the default wake and
  sample transverse velocity for 16,000 steps.
- [ ] Work through STUDY_GUIDE.md and predict each experiment before running it.
- [ ] Compare the prototype against the independent implementation as it grows.

## Independent student implementation

The remaining checkboxes track the student's own work. Keep the reference
available for comparison. Check off milestones when evidence is available.

## Phase 1 — Numerical solver

- [ ] 1.1 Choose storage and document axes, direction order and weights.
  Trace a 4 × 3 grid, verify unique indices, opposite pairs and unit weight sum.
- [ ] 1.2 Initialize a stationary grid at unit density using the weights.
  Verify every site and ensure the two buffers have independent storage.
- [ ] 1.3 Reconstruct density and velocity. Check rest and a hand-calculated
  asymmetric population set with nonzero momentum.
- [ ] 1.4 Compute second-order equilibrium. Recover the prescribed density
  and both momentum components for a small nonzero velocity.
- [ ] 1.5 Apply BGK collision. Check equilibrium is unchanged and a perturbed
  site conserves mass and momentum without forcing.
- [ ] 1.6 Stream between buffers. Trace all nine directions from an interior
  site, including the stationary population.
- [ ] 1.7 Add periodic boundaries. Trace edge and diagonal corner crossings.
  Verify each destination slot is written once before swapping buffers.

## Phase 2 — Scientific validation

- [ ] Run stationary and uniform periodic flows. Measure field errors and
  total mass drift over time against documented tolerances.
- [ ] Compare periodic shear wave decay with the analytical decay rate.
- [ ] Compare Poiseuille flow with the parabolic profile and quantify error
  under refinement. Run after the wall and driving mechanisms in Phase 3.

## Phase 3 — Virtual wind tunnel

- [ ] Implement solid masks and bounce-back. Check wall placement and slip.
- [ ] Add inlet and outlet conditions. Check net mass balance and validate
  driven channel flow before introducing a cylinder.
- [ ] Document Reynolds number, lattice speed, viscosity and resolution.
  Simulate cylinder flow and quantify von Kármán shedding from a wake signal.

## Phase 4 — Interactive visualization

- [ ] Plot velocity, pressure and vorticity with Python and Matplotlib.
- [ ] Connect the validated independent solver to a real-time viewer and interactive obstacles
  and parameters. Verify rendering frequency does not change the solution.

## Phase 5 — Performance engineering

- [ ] Benchmark serial performance in millions of lattice updates per second
  (MLUPS). Record grid, hardware, compiler flags and timing method.
- [ ] Compare AoS and SoA, measure cache effects, then evaluate OpenMP and
  SIMD separately. Repeat correctness checks for each version.

## Phase 6 — Research

- [ ] Package reproducible experiments, grid convergence studies and
  performance results with scripts and input parameters.
- [ ] Write a technical report covering methods, errors, limitations and
  potential research extensions.
