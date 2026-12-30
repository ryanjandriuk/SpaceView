# SpaceView

A GPU raymarcher that renders shapes in different three-dimensional spaces. You can change how
distance is measured (the norm or metric), what adding and scaling mean (the vector space), the path
light takes (the rays), and the shapes (the scene).

![A grid floor and two mirrored spheres in spherical space](images/hero.png)

The `grid` scene from the same camera position. Only the space, rays or norm changes:

| Flat | Hyperbolic | Spherical |
|:---:|:---:|:---:|
| ![Flat grid](images/flat.png) | ![Grid in hyperbolic space](images/hyperbolic.png) | ![Grid in spherical space](images/spherical.png) |
| `standard`, `euclidean`, `geodesic` | `hyperbolic`, `euclidean`, `geodesic` | `spherical`, `euclidean`, `geodesic` |

| Falling light | Chebyshev norm | Dodecahedron norm |
|:---:|:---:|:---:|
| ![Grid seen with falling light](images/falling.png) | ![Grid with the Chebyshev norm](images/chebyshev.png) | ![Grid with the dodecahedron norm](images/dodecahedron.png) |
| `standard`, `euclidean`, `falling` | `standard`, `chebyshev`, `geodesic` | `standard`, `dodecahedron`, `geodesic` |

## Build

Requires Windows x64, CMake 3.20+, Visual Studio 2022 and OpenGL 3.3. The first build downloads GLFW,
so it needs an internet connection.

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\Release\SpaceView.exe
```

## Adding your own

Each folder in `shaders/` has a commented example. Copy it, rename it and edit it, then press R in the
app to load it. The file name is the name shown in the app. No rebuild or C++ change is needed.

| To add a | Start from | Select with |
|----------|------------|-------------|
| norm | `shaders/metrics/example_norm.glsl` | Left / Right |
| metric | `shaders/metrics/example_metric.glsl` | Left / Right |
| vector space | `shaders/vector_spaces/example.glsl` | Tab |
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
| `sol` | going up stretches one direction and shrinks the other (Sol geometry); slow |

| Rays | Path |
|------|------|
| `geodesic` | the straightest path through the space |
| `falling` | curves downward like a thrown ball |

The curved spaces look best with `euclidean` and `geodesic`. Other norms can leave ragged edges.

## Controls

| Key | Action |
|-----|--------|
| Left / Right | previous / next norm or metric |
| Tab | next vector space |
| F | next ray path |
| C | next scene |
| Q / E | decrease / increase p in the `lp` norm |
| Z / X | decrease / increase the radius of the curved spaces |
| R | reload shaders |
| V | toggle vsync |
| Click, then move the mouse | look around; Esc releases the mouse |
| W/S, A/D | move forward/back, left/right, relative to the view |
| Space / Ctrl | move up / down |
| Up / Down | change focal length |
