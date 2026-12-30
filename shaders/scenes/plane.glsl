const Light LIGHTS[] = Light[](Light(vec3(1.6, -0.9, 1.0), 0.2, vec3(1.0, 0.85, 0.6), 8.0));

float scene(vec3 p)
{
    float d = plane(p, vec3(3.0, 0.0, 2.775), vec3(3.0, 0.0, -5.225));
    d = min(d, sphere(p, vec3(4.5, 0.9, -0.5), 0.7));
    return min(d, sphere(p, vec3(3.6, -0.9, -0.8), 0.4));
}
