const Light LIGHTS[] = Light[](Light(vec3(1.6, -0.9, 1.0), 0.2, vec3(1.0, 0.85, 0.6), 8.0));

vec3 low = fromCoords(vec3(4.0, 2.0, -1.0));
vec3 high = fromCoords(vec3(4.0, 3.0, 1.0));
vec3 right = fromCoords(vec3(4.0, -3.0, 2.0));
vec3 middle = fromCoords(vec3(3.0, 0.0, 0.0));
vec3 above = fromCoords(vec3(4.4, 0.0, 1.5));

float scene(vec3 p)
{
    float d = sphere(p, low, 1.0);
    d = min(d, sphere(p, high, 0.9));
    d = min(d, sphere(p, right, 1.1));
    d = min(d, sphere(p, middle, 0.8));
    return min(d, sphere(p, above, 0.65));
}
