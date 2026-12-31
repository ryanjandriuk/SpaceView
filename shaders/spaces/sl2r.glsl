// The universal cover of SL(2, R): a line twisted around every point of a hyperbolic plane.
// xy is 2R sinh(r / 2R) along the direction in the plane, so it keeps its precision far out. z is the height on the line.
uniform float u_radius;

const int ROOT_STEPS = 3;

bool contains(vec3 a) { return length(a.xy) < 200.0 * u_radius; }

// atan(sqrt(p)) / sqrt(p), continued to p > -1. q is 1 + p.
float atanRatio(float p, float q)
{
    if (abs(p) < 0.12) return 1.0 - p * (1.0 / 3.0 - p * (1.0 / 5.0 - p * (1.0 / 7.0 - p * (1.0 / 9.0 - p * (1.0 / 11.0 - p / 13.0)))));
    float s = sqrt(abs(p));
    return p > 0.0 ? atan(s) / s : log((1.0 + s) * (1.0 + s) / q) / (2.0 * s);
}

// GPU atan() is too rough near zero.
float fineAtan(float x) { return x * x < 0.12 ? x * atanRatio(x * x, 1.0) : atan(x); }

vec2 turn(vec2 v, vec2 by) { return vec2(v.x * by.x - v.y * by.y, v.x * by.y + v.y * by.x); }

// Light aiming can shoot far past contains(), where products of points would overflow.
vec2 capped(vec2 p) { return p * min(1.0, 1e15 / max(max(abs(p.x), abs(p.y)), 1.0)); }

vec3 fromCoords(vec3 c)
{
    c /= u_radius;
    float r = length(c.xy), h = abs(c.z);
    float d = 0.25 * (r - h) * (r + h);
    float s = sqrt(abs(d));
    float co, si, angle;
    if (s < 1.0)
    {
        co = 1.0 + d / 2.0 * (1.0 + d / 12.0 * (1.0 + d / 30.0 * (1.0 + d / 56.0 * (1.0 + d / 90.0))));
        si = 1.0 + d / 6.0 * (1.0 + d / 20.0 * (1.0 + d / 42.0 * (1.0 + d / 72.0)));
        angle = fineAtan(0.5 * h * si / co);
    }
    else if (d > 0.0)
    {
        float e = exp(min(s, 40.0));
        co = 0.5 * (e + 1.0 / e);
        si = 0.5 * (e - 1.0 / e) / s;
        angle = fineAtan(0.5 * h * si / co);
    }
    else
    {
        co = cos(s);
        si = sin(s);
        float k = 0.5 * h / s - 1.0;
        angle = s + fineAtan(k * si * co / (1.0 + k * si * si));
        si /= s;
    }
    vec2 by = normalize(vec2(co, 0.5 * c.z * si));
    return u_radius * vec3(capped(si * turn(c.xy, by)), 2.0 * c.z - 2.0 * sign(c.z) * angle);
}

// A shortest geodesic is found from q = tan(angle / 2), the turn it makes around the start, in (0, 1 / t).
// On the z axis beyond 2 pi R a whole circle of geodesics is shortest. The one towards +x is returned.
vec3 toCoords(vec3 a)
{
    float r = length(a.xy);
    float u = r / (2.0 * u_radius), z = max(abs(a.z) / u_radius, 1e-12);
    float a1 = sqrt(1.0 + u * u) + 1.0;
    float t = max(u / a1, 1e-10), minus = 2.0 / a1, plus = 2.0 - minus;

    float w = 2.0 * z / (4.0 * plus * atanRatio(-t * t, minus) - 2.0);
    float cube = 1.5708 * t * t, root = pow(cube, 1.0 / 3.0);
    float q;
    if (w < 6.2831)
    {
        q = tan(0.25 * w);
        q /= 1.0 + q * min(root, cube * q * q);
    }
    else
    {
        float x = 12.5664 / (w + 6.2832);
        q = 1.0 / min(root, sqrt(cube / max(1.5708 * (1.0 - x * x), 1e-9)));
    }
    q = min(q, 0.9999 / t);

    float height, miss, width;
    for (int i = 0; i <= ROOT_STEPS; i++)
    {
        float e = 1.0 - t * q * t * q;
        float qq = 1.0 + q * q;
        float p = (q - t) * (q + t) / e, p1 = qq * minus / e;
        float j = atanRatio(p, p1);
        height = 4.0 * plus * q * j / e;
        width = 4.0 * t * qq * j / e;
        float reached = 2.0 * height - 4.0 * fineAtan(q);
        miss = z - reached;
        if (i == ROOT_STEPS) break;

        float dj = abs(p) < 0.05 ? -1.0 / 3.0 + p * (2.0 / 5.0 - p * 3.0 / 7.0) : (1.0 / p1 - j) / (2.0 * p);
        float rate = 4.0 * plus / e * (j * (1.0 + 2.0 * t * q * t * q / e) + 2.0 * q * q * dj * minus * plus / (e * e)) * qq - 2.0;
        float from = reached + 6.2832, to = z + 6.2832;
        float dq = tan(clamp(0.25 * from / rate * miss * (from + to) / (to * to), -1.0, 1.0));
        float next = q * dq < 0.99 ? (q + dq) / (1.0 - q * dq) : 1e30;
        q = clamp(next, 0.3 * q, q / (0.3 + 0.7 * t * q));
    }
    vec2 by = vec2(1.0 - q * q, -2.0 * q * sign(a.z)) / (1.0 + q * q);
    vec2 along = r > 0.0 ? a.xy / r : vec2(1.0, 0.0);
    // Adding what is left of z makes the length right to second order.
    return u_radius * vec3(width * turn(along, by), (height + miss) * sign(a.z));
}

vec3 add(vec3 a, vec3 b)
{
    float angle = a.z / u_radius;
    vec2 p = a.xy / (2.0 * u_radius), q = turn(b.xy, vec2(cos(angle), -sin(angle))) / (2.0 * u_radius);
    float pp = sqrt(1.0 + dot(p, p)), qq = sqrt(1.0 + dot(q, q));
    vec2 n = pp * (p + q) + p * (dot(p - q, p + q) / -(pp + qq));
    p /= pp;
    q /= qq;
    vec2 m = vec2(max(1.0 + dot(p, q), 1e-9), p.x * q.y - p.y * q.x);
    return vec3(2.0 * u_radius * turn(capped(n), normalize(vec2(m.x, -m.y))), a.z + b.z + 2.0 * u_radius * fineAtan(m.y / m.x));
}

vec3 scale(float k, vec3 a)
{
    if (k != -1.0) return fromCoords(k * toCoords(a));
    float angle = a.z / u_radius;
    return vec3(-turn(a.xy, vec2(cos(angle), sin(angle))), -a.z);
}
