uniform float u_radius;

bool contains(vec3 a) { return length(a) < 1.9999 * u_radius; }

vec3 fromCoords(vec3 c)
{
    float r = max(length(c) / (2.0 * u_radius), 1e-12);
    return c * (tanh(r) / r);
}

vec3 toCoords(vec3 a)
{
    float r = max(length(a) / (2.0 * u_radius), 1e-12);
    return a * (atanh(r) / r);
}

vec3 add(vec3 a, vec3 b)
{
    float k = -1.0 / (4.0 * u_radius * u_radius);
    float ab = k * dot(a, b), aa = k * dot(a, a), bb = k * dot(b, b);
    return ((1.0 - 2.0 * ab - bb) * a + (1.0 + aa) * b) / (1.0 - 2.0 * ab + aa * bb);
}

vec3 scale(float k, vec3 a) { return k == -1.0 ? -a : fromCoords(k * toCoords(a)); }
