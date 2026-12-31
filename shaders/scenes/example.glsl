// Two overlapping spheres on a plane, lit by a warm light and a blue one.

// Every scene needs at least one light: center in coordinates, radius, color, power.
// Each light slows rendering down, because every surface point checks it for shadows.
const Light LIGHTS[] = Light[](
    Light(vec3(1.6, -0.9, 1.0), 0.2, vec3(1.0, 0.85, 0.6), 8.0),
    Light(vec3(2.5, 2.2, -0.6), 0.15, vec3(0.3, 0.5, 1.0), 6.0)
);

// Convert fixed points out here, so it's done once per pixel instead of at every step.
vec3 front = fromCoords(vec3(3.0, 0.0, 3.0));
vec3 back = fromCoords(vec3(3.0, 0.0, -5.0));
vec3 big = fromCoords(vec3(4.0, 0.0, 0.0));
vec3 small = fromCoords(vec3(4.0, 1.2, 0.5));

// Returns the distance from p to the nearest surface, or less if the exact distance is hard to find.
//   sphere(p, center, radius) and distanceBetween(a, b) use the selected norm or metric.
//   plane(p, front, back) is the surface equally far from two points, solid on the back side.
//     In spherical, keep them well within half a lap of everything else.
float scene(vec3 p)
{
    float d = plane(p, front, back);
    d = min(d, sphere(p, big, 1.0));
    return min(d, sphere(p, small, 0.7));
}
