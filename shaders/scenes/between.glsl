const float THICKNESS = 0.005;

float scene(vec3 p)
{
    vec3 a = fromCoords(vec3(4.0, -2.0, -0.8));
    vec3 b = fromCoords(vec3(5.0, 2.0, 0.6));
    float detour = distanceBetween(a, p) + distanceBetween(p, b) - distanceBetween(a, b);
    return 0.5 * detour - THICKNESS;
}
