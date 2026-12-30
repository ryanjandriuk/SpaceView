struct Light
{
    vec3 center;
    float radius;
    vec3 color;
    float power;
};

float distanceBetween(vec3 a, vec3 b)
{
#ifdef METRIC_IS_NORM
    return norm(toCoords(add(b, scale(-1.0, a))));
#else
    return metric(toCoords(a), toCoords(b));
#endif
}

float sphere(vec3 p, vec3 center, float radius) { return distanceBetween(p, fromCoords(center)) - radius; }

float plane(vec3 p, vec3 front, vec3 back)
{
    return 0.5 * (distanceBetween(p, fromCoords(back)) - distanceBetween(p, fromCoords(front)));
}
