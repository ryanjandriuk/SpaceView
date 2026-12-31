struct Light
{
    vec3 center;
    float radius;
    vec3 color;
    float power;
};

float exactDistance(vec3 a, vec3 b)
{
#ifdef METRIC_IS_NORM
    return norm(toCoords(add(scale(-1.0, a), b)));
#else
    return metric(toCoords(a), toCoords(b));
#endif
}

#if defined(HAS_QUICK_DISTANCE) && defined(METRIC_IS_LENGTH)
#define QUICK_DISTANCES
bool g_quick = false;
float g_error = 0.0;

float quickDistanceBetween(vec3 a, vec3 b)
{
    float error, d = quickDistance(a, b, error);
    g_error = max(g_error, error);
    return d;
}

float distanceBetween(vec3 a, vec3 b) { return g_quick ? quickDistanceBetween(a, b) : exactDistance(a, b); }
#else
float quickDistanceBetween(vec3 a, vec3 b) { return exactDistance(a, b); }
float distanceBetween(vec3 a, vec3 b) { return exactDistance(a, b); }
#endif

float sphere(vec3 p, vec3 center, float radius) { return distanceBetween(p, center) - radius; }

float plane(vec3 p, vec3 front, vec3 back)
{
    return 0.5 * (distanceBetween(p, back) - distanceBetween(p, front));
}
