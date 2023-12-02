# SpaceView

A CPU raymarcher that renders spheres under different norms on R³. Distances and vector
operations go through a `NormedSpace`, so changing the norm changes what a "sphere" looks like.
Rays are straight lines.

## Build

Requires Windows x64, CMake 3.20+ and Visual Studio 2022. Eigen and GLFW are in `third_party/`.

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\Release\SpaceView.exe
```

## Choosing a norm

Change `EuclideanNormR3` at the top of `main()` in `src/main.cpp`:

| Norm | Unit sphere |
|------|-------------|
| `EuclideanNormR3` | sphere |
| `ChebyshevNormR3` | cube |
| `TaxicabNormR3` | octahedron |
| `LOneHalfNormR3` | star; breaks the triangle inequality, so the marcher can overshoot surfaces |

## Controls

W/S forward/back, A/D left/right, Space/Ctrl up/down, Up/Down arrows change focal length.
