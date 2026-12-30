# SpaceView

A GPU raymarcher that renders spheres under different norms and metrics on R³. Changing how
distance is measured changes what a "sphere" looks like. Rays are straight lines.

## Build

Requires Windows x64, CMake 3.20+, Visual Studio 2022 and OpenGL 3.3. GLFW and glad are in
`third_party/`.

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\Release\SpaceView.exe
```

## Adding a norm or metric

1. Create a file in `shaders/spaces/`, such as `l4.glsl`. The file name is the name shown in the app.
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
- **All white:** anything farther than 100 from the camera, by your measure, is background.
- **Redefinition error:** a helper has the same name as something in `shaders/raymarch.frag`. A norm
  file can't use the name `metric`, because the app defines it from your norm.

### Included spaces

| File | Unit sphere |
|------|-------------|
| `euclidean` | sphere |
| `chebyshev` | cube |
| `taxicab` | octahedron |
| `dodecahedron` | dodecahedron |
| `lp` | slides from star to octahedron to sphere to cube as p grows; not a norm below p = 1 |
| `l_one_half` | star; breaks the triangle inequality |
| `twist` | depends on position; a metric that is not a norm |

The scene, lighting and marching loop are in `shaders/raymarch.frag`.

## Controls

| Key | Action |
|-----|--------|
| Left / Right | previous / next space |
| Q / E | decrease / increase p in the `lp` space |
| R | reload shaders |
| V | toggle vsync |
| Click, then move the mouse | look around; Esc releases the mouse |
| W/S, A/D | move forward/back, left/right, relative to the view |
| Space / Ctrl | move up / down |
| Up / Down | change focal length |
