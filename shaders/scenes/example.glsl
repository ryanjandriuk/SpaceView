// Two overlapping spheres.
//
// Returns the distance from p to the nearest surface, or less if the exact distance is hard to find.
//   sphere(p, center, radius) takes the center in coordinates.
//   distanceBetween(a, b) uses the selected norm or metric. Convert coordinates with fromCoords first.
float scene(vec3 p)
{
    float d = sphere(p, vec3(4.0, 0.0, 0.0), 1.0);
    return min(d, sphere(p, vec3(4.0, 1.2, 0.5), 0.7));
}
