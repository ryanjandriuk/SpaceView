const float CURVATURE_RADIUS = 4.0;
// Light is back where it started after one lap.
#define MAX_DIST (6.2832 * CURVATURE_RADIUS)
const float CURVATURE = 1.0 / (4.0 * CURVATURE_RADIUS * CURVATURE_RADIUS);

bool contains(vec3 a) { return length(a) < 1e6; }

vec3 fromCoords(vec3 c)
{
    float r = max(length(c) / (2.0 * CURVATURE_RADIUS), 1e-12);
    return c * (tan(r) / r);
}

vec3 toCoords(vec3 a)
{
    float r = max(length(a) / (2.0 * CURVATURE_RADIUS), 1e-12);
    return a * (atan(r) / r);
}

vec3 add(vec3 a, vec3 b)
{
    float ab = CURVATURE * dot(a, b), aa = CURVATURE * dot(a, a), bb = CURVATURE * dot(b, b);
    return ((1.0 - 2.0 * ab - bb) * a + (1.0 + aa) * b) / (1.0 - 2.0 * ab + aa * bb);
}

vec3 scale(float k, vec3 a) { return k == -1.0 ? -a : fromCoords(k * toCoords(a)); }
