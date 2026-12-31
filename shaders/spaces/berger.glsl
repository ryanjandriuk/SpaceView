// A Berger sphere: a 3-sphere made of circles along z, each shrunk or stretched to u_fiber times its length.
// Points are unit quaternions, projected from the far pole onto three numbers.
uniform float u_radius;
uniform float u_fiber;

#define MAX_DIST (6.2832 * u_radius)

const int ROOT_STEPS = 8;

bool contains(vec3 a) { return !any(isnan(a)) && length(a) < 1e6; }

// GPU sin() is too rough near zero.
vec2 cosSin(float x)
{
    float xx = x * x;
    return xx > 1.0 ? vec2(cos(x), sin(x)) : vec2(
        1.0 - xx * (1.0 / 2.0 - xx * (1.0 / 24.0 - xx * (1.0 / 720.0 - xx * (1.0 / 40320.0 - xx / 3628800.0)))),
        x * (1.0 - xx * (1.0 / 6.0 - xx * (1.0 / 120.0 - xx * (1.0 / 5040.0 - xx / 362880.0))))
    );
}

// The angle in [0, PI] with sine s and cosine c, divided by s.
// atan(s, c) would be simpler, but makes the shader take several times longer to compile.
float angleRatio(float s, float c)
{
    float x = s / (1.0 + abs(c)), xx = x * x;
    float ratio = 1.0 + xx * (-0.3333317 + xx * (0.1999414 + xx * (-0.1421421 + xx * (0.1067893 + xx * (-0.0758055 + xx * (0.0435532 + xx * (-0.0165810 + xx * 0.0029745)))))));
    ratio *= 2.0 / (1.0 + abs(c));
    return c > 0.0 ? ratio : 3.14159265 / max(s, 1e-10) - ratio;
}

vec2 turn(vec2 v, vec2 by) { return vec2(v.x * by.x - v.y * by.y, v.x * by.y + v.y * by.x); }

// A geodesic is one of the round sphere, followed by a steady turn along the fiber.
vec3 fromCoords(vec3 c)
{
    c /= u_radius;
    vec3 v = vec3(c.xy, u_fiber * c.z);
    float angle = length(v);
    vec2 round_part = cosSin(angle);
    v *= angle > 1e-10 ? round_part.y / angle : 1.0;

    vec2 by = cosSin((1.0 / u_fiber - u_fiber) * c.z);
    vec3 q = vec3(turn(v.xy, vec2(by.x, -by.y)), v.z * by.x + round_part.x * by.y);
    float w = round_part.x * by.x - v.z * by.y;
    return 2.0 * u_radius * q * (w > 0.0 ? 1.0 / (1.0 + w) : (1.0 - w) / max(dot(q, q), 1e-20));
}

// Finds the shortest geodesic from the part of its height made by the round sphere, an angle in [0, PI].
// Some points past the middle of a sphere with long fibers have a whole circle of shortest geodesics: any one will do.
vec3 toCoords(vec3 a)
{
    const float PI = 3.14159265;
    a /= 2.0 * u_radius;
    float aa = dot(a, a);
    vec3 q = 2.0 * a / (1.0 + aa);
    float w = (1.0 - aa) / (1.0 + aa);

    float across = max(length(q.xy), 1e-10), along = max(length(vec2(q.z, w)), 1e-10);
    float rising = abs(q.z) / along;
    float height = rising * angleRatio(rising, w / along);

    // With long fibers, points high up are easier to solve for from the far end.
    float k = 1.0 / (u_fiber * u_fiber) - 1.0;
    float low = u_fiber * u_fiber * height;
    bool far = k < 0.0 && low > 1.5;
    float side = far ? -1.0 : 1.0;
    float target = far ? PI - height : height;
    k *= side;

    float angle = target / (1.0 + k * along * angleRatio(across, side * along));
    if (far) angle = max(angle, PI - low);
    float up, ratio, miss;
    for (int i = 0; i <= ROOT_STEPS; i++)
    {
        vec2 round_part = along * cosSin(angle);
        up = round_part.y;
        float x = side * round_part.x, s = length(vec2(across, up));
        ratio = angleRatio(s, x);
        miss = target - angle - k * up * ratio;
        if (i == ROOT_STEPS || abs(miss) <= 1e-4 * target) break;

        float rate = 1.0 + k * side * (x * ratio * across * across + up * up) / max(s * s, 1e-20);
        angle = clamp(angle + miss / max(rate, 1e-3), 0.0, PI);
    }

    float twist = k * side * up * ratio * (q.z < 0.0 ? -1.0 : 1.0);
    vec2 flat_part = across > 1e-10 ? q.xy : vec2(1e-10, 0.0);
    // Adding what is left of the height makes the length right to second order.
    float rise = up * ratio / u_fiber + side * miss * u_fiber;
    return u_radius * vec3(ratio * turn(flat_part, cosSin(twist)), q.z < 0.0 ? -rise : rise);
}

vec3 add(vec3 a, vec3 b)
{
    float k = 1.0 / (4.0 * u_radius * u_radius);
    float ab = k * dot(a, b), aa = k * dot(a, a), bb = k * dot(b, b);
    return ((1.0 - bb) * a + (1.0 - aa) * b + cross(a, b) / u_radius) / max(1.0 - 2.0 * ab + aa * bb, 1e-9);
}

vec3 scale(float k, vec3 a) { return k == -1.0 ? -a : fromCoords(k * toCoords(a)); }
