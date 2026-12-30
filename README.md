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

## Adding a norm or metric

1. Create a file in `shaders/metrics/`, such as `l4.glsl`. The file name is the name shown in the app.
2. Define one function in it: `norm` or `metric`. Helper functions and constants are fine too.
3. Press R in the app, then Left/Right to select it. No rebuild or C++ change is needed.

### Norm

Use a norm when distance depends only on the difference between two points. The app uses
`norm(b - a)` as the distance.

```glsl
// l4.glsl: a cube with rounded edges
float norm(vec3 v)
{
    v *= v;
    return pow(dot(v, v), 0.25);
}
```

It must satisfy:

- `norm(v)` is 0 only when `v` is zero, and positive otherwise
- `norm(k * v) == abs(k) * norm(v)`
- `norm(a + b) <= norm(a) + norm(b)`

### Metric

Use a metric when distance also depends on where the points are. This is slower than a norm.
An easy way to make a valid one is to warp space with a one-to-one function and measure there:

```glsl
// wave.glsl: space rippled along x
vec3 f(vec3 p)
{
    p.z += 0.5 * sin(2.0 * p.x);
    return p;
}

float metric(vec3 a, vec3 b) { return distance(f(a), f(b)); }
```

It must satisfy:

- `metric(a, b)` is 0 only when `a == b`, and positive otherwise
- `metric(a, b) == metric(b, a)`
- `metric(a, c) <= metric(a, b) + metric(b, c)`

### Adjustable parameter

Declare `uniform float u_p;` in your file to use the value that Q and E slide between 0.25 and 32.
See `lp.glsl`.

### If it looks wrong

- **Error in the console:** the line number refers to your file. The last working version stays loaded.
- **Holes or missing pieces:** the triangle inequality (the last rule in each list) probably fails, so
  the marcher overshoots surfaces.
- **All dark:** light stops after travelling 100, by your measure.
- **Redefinition error:** a helper has the same name as something in `shaders/raymarch.frag`. The
  selected files can't share names with each other either.

### Included norms and metrics

| File | Unit sphere |
|------|-------------|
| `euclidean` | sphere |
| `chebyshev` | cube |
| `taxicab` | octahedron |
| `dodecahedron` | dodecahedron |
| `lp` | slides from star to octahedron to sphere to cube as p grows; not a norm below p = 1 |
| `l_one_half` | star; breaks the triangle inequality |
| `twist` | depends on position; a metric that is not a norm |

## Adding a vector space

Create a file in `shaders/vector_spaces/`, press R, then Tab to select it. It defines
which triples of numbers are vectors, what adding and scaling mean, and how to convert a vector to and
from three ordinary numbers, its coordinates:

```glsl
// velocity.glsl: each component is a speed between -1 and 1, added as in special relativity
bool contains(vec3 a) { return all(lessThan(abs(a), vec3(1.0))); }

vec3 add(vec3 a, vec3 b) { return (a + b) / (1.0 + a * b); }
vec3 scale(float k, vec3 a) { return tanh(k * atanh(a)); }

vec3 fromCoords(vec3 c) { return tanh(0.2 * c); }
vec3 toCoords(vec3 a) { return atanh(a) / 0.2; }
```

`contains` matters because rays can run out of the space.

Adding and scaling must follow the usual vector space rules. In practice, check that coordinates turn
them into ordinary arithmetic:

- `toCoords(fromCoords(c)) == c`
- `toCoords(add(a, b)) == toCoords(a) + toCoords(b)`
- `toCoords(scale(k, a)) == k * toCoords(a)`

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

- `CURVATURE_RADIUS` sets how curved the space is. Smaller is more curved.
- Coordinates give a point's direction and distance from the starting position.
- Other norms still draw something, but their distances don't fit together properly in a curved
  space, so expect ragged edges. `twist` measures coordinates directly and ignores the curvature.
- In `spherical`, light goes all the way around, so reflections can show the far side of a shape.

## Adding a ray path

Create a file in `shaders/rays/`, press R, then F to select it. It says where light is after leaving
`origin` in direction `v` for a parameter `t`:

```glsl
// spiral.glsl: light that twists around the x axis
vec3 ray(vec3 origin, vec3 v, float t)
{
    float angle = 0.1 * t;
    float c = cos(angle), s = sin(angle);
    return origin + t * vec3(v.x, c * v.y - s * v.z, s * v.y + c * v.z);
}
```

- `ray(origin, v, 0.0)` must be `origin`, and light must start out in the direction `v`.
- `v` is a velocity. Its length is 1 at the camera, but can change after a reflection.
- `t` doesn't have to measure distance. The marcher works out how far each step goes.
- Rays shouldn't double back sharply, or a step can jump over something.
- The vector space's functions (`add`, `scale`, `fromCoords`, `toCoords`) are available.

| File | Path |
|------|------|
| `straight` | straight through the raw numbers |
| `geodesic` | follows the space's own `add`; the shortest path when used with `euclidean` |
| `falling` | curves downward like a thrown ball |

## Adding a scene

Create a file in `shaders/scenes/`, press R, then C to select it. It says how far a point is from the
nearest surface, or less than that if the exact distance is hard to find:

```glsl
// two.glsl: two overlapping spheres
float scene(vec3 p)
{
    return min(sphere(p, vec3(4.0, 0.0, 0.0), 1.0), sphere(p, vec3(4.0, 1.2, 0.5), 0.7));
}
```

- `sphere(p, center, radius)` takes the center in coordinates.
- `distanceBetween(a, b)` uses the selected norm or metric. Its points are vectors, so convert
  coordinates with `fromCoords` first.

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

## Light

One glowing sphere, `LIGHT`, lights every scene. Its light follows the selected ray path, so shadows
bend with it. It fades with the square of the distance, measured by the selected norm or metric.
`LIGHT_POWER`, `LIGHT_COLOR` and `AMBIENT` (the light in shadows) are next to `REFLECTIVITY`.

## Controls

| Key | Action |
|-----|--------|
| Left / Right | previous / next norm or metric |
| Tab | next vector space |
| F | next ray path |
| C | next scene |
| Q / E | decrease / increase p in the `lp` norm |
| R | reload shaders |
| V | toggle vsync |
| Click, then move the mouse | look around; Esc releases the mouse |
| W/S, A/D | move forward/back, left/right, relative to the view |
| Space / Ctrl | move up / down |
| Up / Down | change focal length |
