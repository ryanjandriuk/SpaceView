# SpaceView

A GPU raymarcher that renders shapes in different three-dimensional spaces. You can change how
distance is measured (the norm or metric), what adding and scaling mean (the vector space), the path
light takes (the rays), and the shapes (the scene).

![A grid floor and two mirrored spheres in spherical space](images/hero.png)

The `grid` scene from the same camera position. Only the space, rays or norm changes:

| Flat | Hyperbolic | Spherical |
|:---:|:---:|:---:|
| ![Flat grid](images/flat.png) | ![Grid in hyperbolic space](images/hyperbolic.png) | ![Grid in spherical space](images/spherical.png) |
| `standard`, `euclidean`, `straight` | `hyperbolic`, `euclidean`, `geodesic` | `spherical`, `euclidean`, `geodesic` |

| Falling light | Chebyshev norm | Dodecahedron norm |
|:---:|:---:|:---:|
| ![Grid seen with falling light](images/falling.png) | ![Grid with the Chebyshev norm](images/chebyshev.png) | ![Grid with the dodecahedron norm](images/dodecahedron.png) |
| `standard`, `euclidean`, `falling` | `standard`, `chebyshev`, `straight` | `standard`, `dodecahedron`, `straight` |

## Build

Requires Windows x64, CMake 3.20+, Visual Studio 2022 and OpenGL 3.3. GLFW and glad are in
`third_party/`.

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
- **Holes or missing pieces:** the norm or metric probably fails the triangle inequality (the last rule
  in its example), so the marcher overshoots surfaces.
- **All dark:** light stops after travelling 100, by your measure.
- **Redefinition error:** a helper has the same name as something in `shaders/raymarch.frag` or
  `shaders/common.glsl`. The selected files can't share names with each other either.

## Vector spaces

Norms, metrics, the camera and the scene all work in coordinates, so existing norms need no changes.

With `straight` rays these spaces look warped, because light crosses the raw numbers and ignores the
space's own adding. With `geodesic` rays every vector space looks like `standard`: all
three-dimensional real vector spaces are R³ with different labels.

| File | Adding | Scaling | Vectors |
|------|--------|---------|---------|
| `standard` | `a + b` | `k * a` | all triples |
| `multiplicative` | `a * b` | `a` to the power `k` | triples of positive numbers; zero is (1, 1, 1) |
| `cubic` | cube root of `a³ + b³` | cube root of `k`, times `a` | all triples |

## Curved spaces

Two files in `shaders/vector_spaces/` are not vector spaces, because their `add` depends on the order
and grouping of its inputs:

| File | Space | Raw numbers |
|------|-------|-------------|
| `hyperbolic` | constant negative curvature | the Poincaré ball |
| `spherical` | constant positive curvature | stereographic projection of a 3-sphere |

To see the real geometry, use them with `euclidean` and `geodesic`. Their `add` is Möbius addition,
which makes `euclidean` measure the true curved distance. Both ways of flattening the space keep
angles correct, so lighting and reflections need nothing extra.

- Z and X change the radius of curvature between 1 and 64 while the app runs. Smaller is more curved.
  Your own space can use the same value by declaring `uniform float u_radius;`.
- Coordinates give a point's direction and distance from the starting position.
- Other norms still draw something, but their distances don't fit together properly in a curved
  space, so expect ragged edges. `twist` measures coordinates directly and ignores the curvature.
- In `spherical`, light goes all the way around, so reflections can show the far side of a shape.

## Ray paths

| File | Path |
|------|------|
| `straight` | straight through the raw numbers |
| `geodesic` | follows the space's own `add`; the shortest path when used with `euclidean` |
| `falling` | curves downward like a thrown ball |

## Scenes

| File | Shapes |
|------|--------|
| `spheres` | five spheres |
| `between` | every point between two points `a` and `b` |
| `grid` | two spheres on a floor of grid lines |

A point `x` is between `a` and `b` when stopping there adds nothing to the trip:
`metric(a, x) + metric(x, b) == metric(a, b)`. In Euclidean space that's a line segment. In taxicab
it's a solid box, because many different routes are equally short. The scene adds a little thickness,
since a line would be invisible. In `l_one_half`, and `lp` below p = 1, a detour can be shorter than
going direct, so the shape isn't meaningful.

## Reflections

Light bounces off surfaces and carries on along the selected ray path, in the same space. The bounce
is the usual mirror rule, applied to the raw numbers. `REFLECTIVITY` (0 is matte, close to 1 is a
mirror) and `MAX_BOUNCES` are at the top of `shaders/raymarch.frag`.

## Lights

Each scene lists its own lights in `LIGHTS`, as many as you like, each with a center, radius, color and
power:

```glsl
const Light LIGHTS[] = Light[](
    Light(vec3(1.6, -0.9, 1.0), 0.2, vec3(1.0, 0.85, 0.6), 8.0),
    Light(vec3(2.5, 2.2, -0.6), 0.15, vec3(0.3, 0.5, 1.0), 6.0)
);
```

Lights are glowing spheres. Their light follows the selected ray path, so shadows bend with it, and it
fades with the square of the distance, measured by the selected norm or metric. Every light needs its
own shadow check, so each one slows rendering down. `AMBIENT` (the light in shadows) is next to
`REFLECTIVITY`.

## Controls

| Key | Action |
|-----|--------|
| Left / Right | previous / next norm or metric |
| Tab | next vector space |
| F | next ray path |
| C | next scene |
| Q / E | decrease / increase p in the `lp` norm |
| Z / X | decrease / increase the radius of `spherical` and `hyperbolic` |
| R | reload shaders |
| V | toggle vsync |
| Click, then move the mouse | look around; Esc releases the mouse |
| W/S, A/D | move forward/back, left/right, relative to the view |
| Space / Ctrl | move up / down |
| Up / Down | change focal length |
