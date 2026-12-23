# Wake Lab

An interactive, double-precision D2Q9 BGK wind tunnel for learning how
local population updates produce a macroscopic wake. The solver uses only
the C++20 standard library. The viewer uses raylib 5.5 or newer.

![Rendered vorticity field at step 8392](docs/wake.png)

## CachyOS Linux

From the repository root, with an active desktop and OpenGL support, run

```sh
sudo pacman -Syu --needed base-devel cmake raylib
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/wake
```

For a local raylib installation add `-DCMAKE_PREFIX_PATH=/path/to/prefix`
to the configure command. The prefix should contain include/raylib.h
and lib/libraylib.so. The window is 1280 × 760.

## First experiment

Leave the defaults running in vorticity mode. Watch the shear layers peel
off the cylinder, then alternate downstream. Look around steps 6000–10000.
Blue is counterclockwise and orange is clockwise in screen coordinates.
White marks solids. Colors saturate beyond the displayed endpoints.

| Input | Effect |
|---|---|
| 1 / 2 / 3 | Speed / vorticity / density |
| V | Toggle velocity arrows |
| Space / N | Pause or resume / advance one tick and pause |
| Up / Down | Double or halve steps per frame, 1–64 |
| A / D | Decrease or increase inlet speed by 0.005, range 0–0.065 |
| J / L | Decrease or increase kinematic viscosity by 0.0005, range 0.006–0.04 |
| Left click or drag | Inspect a site marked by a ring |
| Right drag / Left Shift + right drag | Paint / erase solid sites |
| R | Restore the cylinder at the current physical settings and clear errors |
| Escape | Exit |

Parameter changes apply to upcoming updates. Reset for comparable initial
conditions. High speeds, abrupt edits or narrow gaps can trigger a stop.
Reduce inlet speed or raise viscosity and press R. The two outermost
columns on each side are protected from drawing.

## Headless verification

No graphics library or display is required for these commands.

```sh
cmake -S . -B build-headless -DBUILD_VIEWER=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-headless -j
ctest --test-dir build-headless -V
./build-headless/check_flow --probe > wake.dat
```

The optional probe writes step and vertical velocity at (120,60) every
200 steps through 16000. On Debian Linux with GCC 14.2 in Release mode,
rest and oblique uniform flow each gave maximum error 4.44e-16 after 100
steps. Periodic mass drift divided by initial mass was 3.56e-15, and
both momentum drifts on the same scale were below 2.4e-16. With a fixed
wall site, relative mass drift was 3.80e-15. The 1e-12 tolerance allows
roundoff to accumulate over repeated double-precision updates while
remaining much smaller than the imposed 0.002 perturbation. Tests also
check open ends after 800 steps and inject invalid data.

The default probe yielded +0.037516 at step 14600 and -0.0380516 at
15400. This is evidence of an alternating wake. Accurate shedding
frequencies and drag coefficients still need convergence studies.

See [architecture](ARCHITECTURE.md), [study guide](STUDY_GUIDE.md)
and the [roadmap](ROADMAP.md).
