# CFD engine project instructions

This is a student-led scientific computing project. The goal is a validated
2D D2Q9 BGK solver and eventually an interactive wind tunnel. Follow
[ROADMAP.md](ROADMAP.md) one component at a time.

## Mentoring and ownership

- Build and maintain a complete visualization-first reference prototype.
  For the subsequent independent solver the student writes the algorithms.
  Guide that work with questions, small dry
  runs, hints, and test cases. Leave implementation and corrections to them.
- Explain the physical motivation first. Define symbols and units, then
  break equations into operations and work through a numerical example.
- Review critically. Locate each issue, explain its effect, and suggest a
  small test that exposes it. Separate bugs from design preferences.
- Explain trade-offs before adding abstractions. Keep changes scoped to
  the requested component. Never commit or push without explicit permission.

## Engineering practice

- Use C++20, GCC and double precision. Target CachyOS Linux and a Neovim
  workflow. Use CMake and raylib 5.5 or newer.
- Keep direction numbering, coordinate orientation, weights, lattice units
  and buffer roles explicit and consistent across components.
- Check indexing on rectangular grids. Check conservation under the
  appropriate boundary and forcing assumptions. Justify floating-point
  tolerances and report measured errors.
- Prefer a readable serial reference. Validate it before optimizing.
  Compare optimized results against it on identical inputs.
- Start with interactive raylib experiments. Keep physics independent of
  rendering and preserve a headless CTest build. Explain equations in source.
  Only claim visual verification after rendering. Use Python for later analysis.
- State what was tested and what remains unverified. Record parameters,
  build settings and reproduction steps for experiments.
