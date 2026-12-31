uniform float u_radius;

// Light is back where it started after one lap.
#define MAX_DIST (6.2832 * u_radius)

bool contains(vec3 a) { return length(a) < 1e6; }

vec3 fromCoords(vec3 c)
{
    float r = max(length(c) / (2.0 * u_radius), 1e-12);
    // GPU tan() is too rough near zero, which speckles the image at large radii.
    float stretch = r < 0.1 ? 1.0 + r * r * (1.0 / 3.0 + r * r * 2.0 / 15.0) : tan(r) / r;
    return c * stretch;
}

vec3 toCoords(vec3 a)
{
    float r = max(length(a) / (2.0 * u_radius), 1e-12);
    return a * (atan(r) / r);
}

vec3 add(vec3 a, vec3 b)
{
    float k = 1.0 / (4.0 * u_radius * u_radius);
    float ab = k * dot(a, b), aa = k * dot(a, a), bb = k * dot(b, b);
    return ((1.0 - 2.0 * ab - bb) * a + (1.0 + aa) * b) / (1.0 - 2.0 * ab + aa * bb);
}

vec3 scale(float k, vec3 a) { return k == -1.0 ? -a : fromCoords(k * toCoords(a)); }
