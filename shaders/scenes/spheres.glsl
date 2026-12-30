const Light LIGHTS[] = Light[](Light(vec3(1.6, -0.9, 1.0), 0.2, vec3(1.0, 0.85, 0.6), 8.0));

float scene(vec3 p)
{
    float d = sphere(p, vec3(4.0, 2.0, -1.0), 1.0);
    d = min(d, sphere(p, vec3(4.0, 3.0, 1.0), 0.9));
    d = min(d, sphere(p, vec3(4.0, -3.0, 2.0), 1.1));
    d = min(d, sphere(p, vec3(3.0, 0.0, 0.0), 0.8));
    return min(d, sphere(p, vec3(4.4, 0.0, 1.5), 0.65));
}
