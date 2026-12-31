# SpaceView

[![Build](https://github.com/ryanjandriuk/SpaceView/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/ryanjandriuk/SpaceView/actions/workflows/build.yml)

A GPU raymarcher that renders shapes in different three-dimensional spaces. You can change how
distance is measured (the norm or metric), what adding and scaling mean (the space), the path
light takes (the rays), and the shapes (the scene).

It includes all eight [Thurston geometries](https://en.wikipedia.org/wiki/Geometrization_conjecture#The_eight_Thurston_geometries),
the building blocks of three-dimensional spaces, and the
[Berger spheres](https://en.wikipedia.org/wiki/Berger%27s_sphere), which are 3-spheres squashed or
stretched in one direction.

![A grid floor and two mirrored spheres in spherical space](images/hero.gif)

The `grid` scene from the same camera position. Only the space, rays or norm changes:

| Flat | Hyperbolic | Spherical |
|:---:|:---:|:---:|
| ![Flat grid](images/flat.png) | ![Grid in hyperbolic space](images/hyperbolic.png) | ![Grid in spherical space](images/spherical.png) |
| `standard`, `euclidean`, `geodesic` | `hyperbolic`, `euclidean`, `geodesic` | `spherical`, `euclidean`, `geodesic` |

| Falling rays | Chebyshev norm | Dodecahedron norm |
|:---:|:---:|:---:|
| ![Grid seen with falling rays](images/falling.png) | ![Grid with the Chebyshev norm](images/chebyshev.png) | ![Grid with the dodecahedron norm](images/dodecahedron.png) |
| `standard`, `euclidean`, `falling` | `standard`, `chebyshev`, `geodesic` | `standard`, `dodecahedron`, `geodesic` |

## Build

Requires CMake 3.20+, OpenGL 3.3 and a C++20 compiler with `std::format`, such as Visual Studio 2022,
GCC 13+ or Clang 17+. The first build downloads GLFW, so it needs an internet connection.

### Windows, Visual Studio

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\Release\SpaceView.exe
```

### Windows, Ninja

Run these in the "x64 Native Tools Command Prompt for VS 2022":

```
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
build\SpaceView.exe
```

### Linux

On Debian or Ubuntu, install the libraries GLFW needs first:

```
sudo apt install build-essential cmake libgl-dev libwayland-dev libxkbcommon-dev xorg-dev
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/SpaceView
```

### macOS

Requires macOS 13.3+ and the Xcode command line tools:

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/SpaceView
```

### What has been tested

| Platform | Status |
|----------|--------|
| Windows, Visual Studio 2022 | builds and runs |
| Windows, Ninja with Visual Studio 2022 | builds and runs |
| Linux, GCC 13 | builds, but running it is untested |
| macOS | builds, but running it is untested |

## Adding your own

Each folder in `shaders/` has a commented example. Copy it, rename it and edit it, then press R in the
app to load it. The file name is the name shown in the app. No rebuild or C++ change is needed.

| To add a | Start from | Select with |
|----------|------------|-------------|
| norm | `shaders/metrics/example_norm.glsl` | Left / Right |
| metric | `shaders/metrics/example_metric.glsl` | Left / Right |
| space | `shaders/spaces/example.glsl` | Tab |
| ray path | `shaders/rays/example.glsl` | F |
| scene | `shaders/scenes/example.glsl` | C |

If it looks wrong:

- **Error in the console:** the line number refers to your file. The last working version stays loaded.
- **Holes or missing pieces:** the norm or metric probably breaks one of the rules in its example.
- **All dark:** light stops after travelling 100, by your measure.
- **Redefinition error:** a helper has the same name as something in `raymarch.frag`, `common.glsl` or
  `config.glsl`. The selected files can't share names with each other either.

## Settings

- `shaders/config.glsl` has the rendering settings, such as `MAX_STEPS` and `MAX_BOUNCES`. Press R to
  apply changes.
- `src/config.h` has the app settings, such as the window size. Rebuild to apply changes.

## Spaces and rays

| Space | Description |
|-------|-------------|
| `standard` | ordinary flat space |
| `hyperbolic` | curved so there is more room the further out you go |
| `spherical` | curved so light eventually comes back around |
| `h2xr` | hyperbolic horizontally, flat vertically (H²×R) |
| `s2xr` | spherical horizontally, flat vertically (S²×R) |
| `nil` | going around a loop changes your height (Nil geometry) |
| `sl2r` | like `nil`, but hyperbolic horizontally (SL₂R geometry) |
| `sol` | going up stretches one direction and shrinks the other (Sol geometry) |
| `berger` | like `nil`, but spherical horizontally, with vertical loops that can be shortened or lengthened (Berger sphere) |

| Rays | Path |
|------|------|
| `geodesic` | the straightest path through the space |
| `falling` | curves downward like a thrown ball |

The curved spaces look best with `euclidean` and `geodesic`. Other norms can leave ragged edges.

## Controls

| Key | Action |
|-----|--------|
| Left / Right | previous / next norm or metric |
| Tab | next space |
| F | next ray path |
| C | next scene |
| Q / E | decrease / increase p in the `lp` norm |
| Z / X | decrease / increase the radius of the curved spaces |
| N / M | shorten / lengthen the vertical loops in `berger` (1 is a round sphere) |
| R | reload shaders |
| V | toggle vsync |
| Click, then move the mouse | look around; Esc releases the mouse |
| W/S, A/D | move forward/back, left/right, relative to the view |
| Space / Ctrl | move up / down |
| Up / Down | change focal length |
