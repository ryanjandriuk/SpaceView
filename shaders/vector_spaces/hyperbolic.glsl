const float CURVATURE_RADIUS = 4.0;
const float CURVATURE = -1.0 / (4.0 * CURVATURE_RADIUS * CURVATURE_RADIUS);

bool contains(vec3 a) { return length(a) < 1.9999 * CURVATURE_RADIUS; }

vec3 fromCoords(vec3 c)
{
    float r = max(length(c) / (2.0 * CURVATURE_RADIUS), 1e-12);
    return c * (tanh(r) / r);
}

vec3 toCoords(vec3 a)
{
    float r = max(length(a) / (2.0 * CURVATURE_RADIUS), 1e-12);
    return a * (atanh(r) / r);
}

vec3 add(vec3 a, vec3 b)
{
    float ab = CURVATURE * dot(a, b), aa = CURVATURE * dot(a, a), bb = CURVATURE * dot(b, b);
    return ((1.0 - 2.0 * ab - bb) * a + (1.0 + aa) * b) / (1.0 - 2.0 * ab + aa * bb);
}

vec3 scale(float k, vec3 a) { return k == -1.0 ? -a : fromCoords(k * toCoords(a)); }
