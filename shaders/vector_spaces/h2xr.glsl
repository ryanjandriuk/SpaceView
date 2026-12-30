// x and y are a hyperbolic plane, z is an ordinary line.
uniform float u_radius;

bool contains(vec3 a) { return length(a.xy) < 1.9999 * u_radius; }

vec3 fromCoords(vec3 c)
{
    float r = max(length(c.xy) / (2.0 * u_radius), 1e-12);
    return vec3(c.xy * (tanh(r) / r), c.z);
}

vec3 toCoords(vec3 a)
{
    float r = max(length(a.xy) / (2.0 * u_radius), 1e-12);
    return vec3(a.xy * (atanh(r) / r), a.z);
}

vec3 add(vec3 a, vec3 b)
{
    float k = -1.0 / (4.0 * u_radius * u_radius);
    float ab = k * dot(a.xy, b.xy), aa = k * dot(a.xy, a.xy), bb = k * dot(b.xy, b.xy);
    return vec3(((1.0 - 2.0 * ab - bb) * a.xy + (1.0 + aa) * b.xy) / (1.0 - 2.0 * ab + aa * bb), a.z + b.z);
}

vec3 scale(float k, vec3 a) { return k == -1.0 ? -a : fromCoords(k * toCoords(a)); }
