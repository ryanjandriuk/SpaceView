// Two overlapping spheres on a plane, lit by a warm light and a blue one.

// Every scene needs at least one light: center in coordinates, radius, color, power.
// Each light slows rendering down, because every surface point checks it for shadows.
const Light LIGHTS[] = Light[](
    Light(vec3(1.6, -0.9, 1.0), 0.2, vec3(1.0, 0.85, 0.6), 8.0),
    Light(vec3(2.5, 2.2, -0.6), 0.15, vec3(0.3, 0.5, 1.0), 6.0)
);

// Returns the distance from p to the nearest surface, or less if the exact distance is hard to find.
//   sphere(p, center, radius) takes the center in coordinates.
//   plane(p, front, back) is the surface equally far from two points, solid on the back side. The points are
//     in coordinates. In spherical, keep them well within half a lap of everything else.
//   distanceBetween(a, b) uses the selected norm or metric. Convert coordinates with fromCoords first.
float scene(vec3 p)
{
    float d = plane(p, vec3(3.0, 0.0, 3.0), vec3(3.0, 0.0, -5.0));
    d = min(d, sphere(p, vec3(4.0, 0.0, 0.0), 1.0));
    return min(d, sphere(p, vec3(4.0, 1.2, 0.5), 0.7));
}
