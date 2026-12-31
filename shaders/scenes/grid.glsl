const Light LIGHTS[] = Light[](Light(vec3(1.6, -0.9, 1.0), 0.2, vec3(1.0, 0.85, 0.6), 8.0));
const vec3 LOW = vec3(2.0, -3.0, -1.225);
const vec3 HIGH = vec3(8.0, 3.0, -1.225);
const float SPACING = 0.5;
const float LINE_RADIUS = 0.025;

vec3 big = fromCoords(vec3(4.5, 0.9, -0.5));
vec3 small = fromCoords(vec3(3.6, -0.9, -0.8));

float scene(vec3 p)
{
    vec3 inside = clamp(toCoords(p), LOW, HIGH);
    vec3 snapped = round(inside / SPACING) * SPACING;
    float d = distanceBetween(p, fromCoords(vec3(inside.x, snapped.y, LOW.z)));
    d = min(d, distanceBetween(p, fromCoords(vec3(snapped.x, inside.y, LOW.z)))) - LINE_RADIUS;
    // The nearest line found above is only a guess in some spaces, so take shorter steps.
    d *= 0.25;
    d = min(d, sphere(p, big, 0.7));
    return min(d, sphere(p, small, 0.4));
}
