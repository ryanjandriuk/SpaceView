// Sol: moving up stretches x and shrinks y.
uniform float u_radius;
uniform sampler3D u_distance_table;
uniform sampler3D u_start_table;

// Farther out than this, single precision runs out.
bool contains(vec3 a) { return max(abs(a.x), abs(a.y)) < 1e5 * u_radius && abs(a.z) < 10.0 * u_radius; }

vec3 add(vec3 a, vec3 b)
{
    float e = exp(a.z / u_radius);
    return vec3(a.x + b.x / e, a.y + b.y * e, a.z + b.z);
}

// Built-in asinh() is too rough near zero.
vec3 arsinh(vec3 v)
{
    vec3 a = abs(v), w = v * v;
    vec3 series = v * (1.0 - w * (1.0 / 6.0 - w * (3.0 / 40.0 - w * 5.0 / 112.0)));
    return mix(sign(v) * log(a + sqrt(1.0 + w)), series, lessThan(a, vec3(0.2)));
}

vec3 accurateSinh(vec3 v)
{
    vec3 e = exp(v), w = v * v;
    return mix(0.5 * (e - 1.0 / e), v * (1.0 + w * (1.0 / 6.0 + w / 120.0)), lessThan(abs(v), vec3(0.2)));
}

// Jacobi's sn, cn, dn and j, the integral of (sn / dn)^2, at u for the parameter m = 1 - k. dj is the derivative of j by m.
void jacobi(float u, float k, out float s, out float c, out float d, out float j, out float dj)
{
    float m = 1.0 - k;
    int n = 0;
    for (; n < 10 && u > 0.2; n++) u *= 0.5;
    float w = u * u;
    float a = (2.0 * m - 1.0) / 6.0, b = (1.0 - 16.0 * m * k) / 120.0;
    s = u * (1.0 - w * ((1.0 + m) / 6.0 - w * ((1.0 + 14.0 * m + m * m) / 120.0
        - w * (1.0 + 135.0 * m * (1.0 + m) + m * m * m) / 5040.0)));
    c = sqrt(1.0 - s * s);
    d = sqrt(c * c + k * s * s);
    j = u * w * (1.0 / 3.0 + w * (0.4 * a + w * (a * a + 2.0 * b) / 7.0));
    dj = u * w * w * (2.0 / 15.0 + w * (2.0 * a / 3.0 + (8.0 * m - 4.0) / 15.0) / 7.0);

    // Doubling written without the cancellation that ruins the textbook form when k is tiny.
    for (int i = 0; i < n; i++)
    {
        float s2 = s * s, c2 = c * c, c4 = c2 * c2, g = s2 * (2.0 * c2 + s2);
        float ds = -0.5 * c * d * j, dc = 0.5 * s * d * j, dd = 0.5 * (m * s * c * j - s2 / d);
        float e = c4 + k * g, f = 1.0 / (c4 + 2.0 * s2 * c2 + k * s2 * s2);
        float de = 4.0 * c2 * c * dc - g + 4.0 * k * s * (c * (c * ds + s * dc) + s2 * ds);
        float r = 1.0 / (d * e), t = 2.0 * s2 * s * c * r;
        dj = 2.0 * dj + 2.0 * s2 * (3.0 * c * ds + s * dc) * r - t * (dd / d + de / e);
        j = 2.0 * j + t;
        s = 2.0 * s * c * d * f;
        c = (c4 - k * s2 * s2) * f;
        d = e * f;
    }
}

// dn + cn and dn - cn, without cancellation.
vec2 plusMinus(float sn, float cn, float dn, float k)
{
    float big = dn + abs(cn), small = k * sn * sn / big;
    return cn < 0.0 ? vec2(small, big) : vec2(big, small);
}

// Geodesics are described by half the length times the velocity halfway: p and q are the sum and difference
// of its x and y parts. That turns the endpoint into three products of functions of len and k.
vec3 fromCoords(vec3 c)
{
    vec3 a = max(abs(c) / (2.0 * u_radius), 1e-12);
    float z = c.z / (2.0 * u_radius), len = length(vec2(a.x + a.y, z));
    float k = clamp(4.0 * a.x * a.y / (len * len), 1e-16, 1.0);
    float sn, cn, dn, j, dj;
    jacobi(len, k, sn, cn, dn, j, dj);

    // Halfway velocity.
    float s = sn / len, t = 1.0 + abs(z) * s, f = len / length(vec2(a.x + a.y, z * cn));
    vec2 pm = plusMinus(sn, cn, dn, k), v = vec2(dot(a.xy, pm), dot(a.yx, pm)) * 0.5;
    v *= z > 0.0 ? vec2(1.0 / t, f * f * t) : vec2(f * f * t, 1.0 / t);
    z = f * f * (z * cn * dn + s * (a.x - a.y) * (a.x + a.y));

    float n = 1.0 + 2.0 * (1.0 - k) * j / len, ch = len / length(vec2(v.x + v.y, z * cn)), sh = z * s * ch;
    float sum = (v.x + v.y) * dn * n * ch, diff = (v.x - v.y) * (2.0 * s / dn - cn * n) * ch;
    float e = sh > 0.0 ? ch + sh : 1.0 / (ch - sh);
    vec2 xy = vec2((sum + diff) / e, (sum - diff) * e);
    return u_radius * vec3(mix(xy, -xy, lessThan(c.xy, vec2(0.0))), 2.0 * arsinh(vec3(sh)).z);
}

float solPeriod(float k)
{
    float a = 1.0, b = sqrt(k);
    for (int i = 0; i < 4; i++)
    {
        float g = sqrt(a * b);
        a = 0.5 * (a + b);
        b = g;
    }
    return 3.141593 / a;
}

vec3 solGuess(vec3 g, vec3 t)
{
    vec3 g2 = g * g;
    if (g2.x + g2.y + g2.z < 1.7)
        return g / vec3(1.0466 - 0.0856 * g2.x - 0.0321 * g2.y + 0.8375 * g2.z,
            1.0466 - 0.0856 * g2.y - 0.0321 * g2.x + 0.8375 * g2.z, 0.8843 - 0.2063 * (g2.x + g2.y) + 0.143 * g2.z);

    float sum = t.x + t.y, ratio = t.x * t.y / (sum * sum), w = 0.405285 * t.x * t.y;
    float i = 1.0 / max(w, 1.0), k = i * (1.621139 - 0.621139 * i * (0.9188 + 0.0812 * i) / (0.4561 + 0.5439 * i));
    if (g.z < 0.2 && w > 0.5 && k < 40.0 * ratio)
    {
        // Near the plane z = 0, past the point where the two mirror-image geodesics separate.
        float len = solPeriod(k), len2 = len * len, p2 = 0.25 * k * len2 / ratio;
        float z2 = len2 - p2 + 7.4 * min(w - 1.0, 0.0), a = len2 * len * (2.0 - 1.6 * sqrt(k)) * g.z;
        float z = sqrt(max(z2, 0.0)) + pow(a, 1.0 / 3.0) + 1e-9;
        for (int i = 0; i < 3; i++) z = (2.0 * z * z * z + a) / (3.0 * z * z - z2);
        return vec3(t.xy * sqrt(min(p2, len2) * min(w, 1.0)) / sum, z);
    }

    vec2 r = sqrt(t.xy * t.xy + t.z * t.z), h = arsinh(vec3(r, 0.0)).xy;
    vec2 u = clamp(t.xy / (r * sqrt(1.0 + t.z * t.z)), 1e-20, 1.0), dip = h.yx - g.z;
    vec2 e = (1.0 + sqrt(1.0 - u * u)) / u * exp(dip * dip * dip / (0.3 + dip * dip));
    u = 2.0 / (e + 1.0 / e);
    vec3 v = vec3(u, sqrt(max(1.0 - dot(u, u), min(1.0, g2.z))));
    return v * ((h.x + h.y - g.z) / length(v));
}

vec3 solve(vec3 t, vec3 v, out vec3 start)
{
    for (int i = 0; i < 8; i++)
    {
        float len = length(vec2(v.x + v.y, v.z));
        float k = clamp(4.0 * v.x * v.y / (len * len), 1e-16, 1.0), m = 1.0 - k;
        // Geodesics stop being shortest after one full period.
        float fit = len < 3.1 ? 1.0 : min(1.0, 0.999999 * solPeriod(k) / len);
        v *= fit;
        len *= fit;
        float p = v.x + v.y, q = v.x - v.y, z = v.z;
        float sn, cn, dn, j, dj;
        jacobi(len, k, sn, cn, dn, j, dj);

        float s = sn / len, g = 2.0 * j / len, n = 1.0 + m * g;
        float f1 = dn * n, f2 = 2.0 * s / dn - cn * n;
        float ch = len / length(vec2(p, z * cn));
        float sum = p * f1 * ch, diff = q * f2 * ch;
        vec3 at = max(vec3(0.5 * (sum + diff), 0.5 * (sum - diff), z * s * ch), 0.0), w = sqrt(1.0 + at * at);
        vec3 miss = arsinh((at - t) * (at + t) / max(at * sqrt(1.0 + t * t) + t * w, 1e-30));

        // Derivatives by len (_l), by m (_m), then by v.
        float sn_l = cn * dn, cn_l = -sn * dn, dn_l = -m * sn * cn;
        float sn_m = -0.5 * j * sn_l, cn_m = -0.5 * j * cn_l, dn_m = -0.5 * (j * dn_l + sn * sn / dn);
        float s_l = (sn_l - s) / len, s_m = sn_m / len;
        float n_l = m * (2.0 * sn * sn / (dn * dn) - g) / len, n_m = g + 2.0 * m * dj / len;
        float f1_l = dn_l * n + dn * n_l, f1_m = dn_m * n + dn * n_m;
        float f2_l = 2.0 * (s_l - s * dn_l / dn) / dn - cn_l * n - cn * n_l;
        float f2_m = 2.0 * (s_m - s * dn_m / dn) / dn - cn_m * n - cn * n_m;
        vec3 len_v = vec3(p, p, z) / len, m_v = (2.0 * k * len_v - 4.0 * vec3(v.yx, 0.0) / len) / len;
        vec3 row_z = ch * ch * (vec3(0.0, 0.0, s) + z * (s_l * len_v + s_m * m_v));
        vec3 sum_v = ch * (vec3(f1, f1, 0.0) + p * (f1_l * len_v + f1_m * m_v)) + sum * z * s * row_z;
        vec3 diff_v = ch * (vec3(f2, -f2, 0.0) + q * (f2_l * len_v + f2_m * m_v)) + diff * z * s * row_z;
        vec3 row_x = 0.5 * (sum_v + diff_v) / w.x, row_y = 0.5 * (sum_v - diff_v) / w.y;

        vec3 yz = cross(row_y, row_z);
        vec3 dv = (miss.x * yz + miss.y * cross(row_z, row_x) + miss.z * cross(row_x, row_y)) / dot(row_x, yz);
        float size = length(v);
        dv *= min(1.0, min(0.5 * size / max(length(dv), 1e-30), 2.0 * z / max(-dv.z, 1e-30)));
        dv = max(v - dv, 0.1 * v) - v;
        v += dv;
        if (length(miss) > 3e-4 * min(1.0, size) && i < 7) continue;

        // Back from halfway to the start.
        float dlen = dot(len_v, dv), dm = dot(m_v, dv);
        sn += sn_l * dlen + sn_m * dm;
        cn += cn_l * dlen + cn_m * dm;
        dn += dn_l * dlen + dn_m * dm;
        len = length(vec2(v.x + v.y, v.z));
        k = clamp(4.0 * v.x * v.y / (len * len), 1e-16, 1.0);
        s = sn / len;
        float f = length(vec2(v.x + v.y, v.z * cn)) / len, r = 1.0 + v.z * s;
        vec2 pm = plusMinus(sn, cn, dn, k);
        start = vec3(dot(v.xy, pm) * r, dot(v.yx, pm) * f * f / r, 2.0 * (v.z * cn * dn - s * (v.x - v.y) * (v.x + v.y)));
        break;
    }
    return v;
}

// Both tables are laid out by the coordinates g = (arsinh(t.xy), height), finer near zero.
const vec3 TABLE_END = vec3(14.0, 14.0, 10.0);

// Beyond this, distance grows with the log of x or y to within rounding.
float farAway(float height) { return max(8.0, height + 4.0); }

vec4 tableEntry(int table, vec3 cell)
{
    vec3 g = max(cell * cell * TABLE_END, 1e-4), start;
    vec2 near = min(g.xy, farAway(g.z)), excess = g.xy - near;
    vec3 t = accurateSinh(vec3(near, g.z));
    vec3 v = solve(t, max(solGuess(vec3(near, g.z), t), 1e-15), start);
    return table == 0 ? vec4((length(v) + excess.x + excess.y) / length(g)) : vec4(v / vec3(g.xy, length(g)), 1.0);
}

vec4 lookUp(sampler3D table, vec3 g)
{
    float n = float(textureSize(table, 0).x);
    return textureLod(table, (sqrt(min(g / TABLE_END, 1.0)) * (n - 1.0) + 0.5) / n, 0.0);
}

// A distance straight from the table, for marching. error is about how far off it can be.
#define HAS_QUICK_DISTANCE
float quickDistance(vec3 a, vec3 b, out float error)
{
    float e = exp(0.5 * (a.z + b.z) / u_radius);
    vec3 t = abs(b - a) * (0.5 / u_radius);
    t = b.z < a.z ? vec3(t.y / e, t.x * e, t.z) : vec3(t.x * e, t.y / e, t.z);
    vec3 g = vec3(log(t.xy + sqrt(1.0 + t.xy * t.xy)), t.z);
    vec2 excess = max(g.xy - TABLE_END.xy, 0.0);
    g.xy -= excess;
    float size = length(g), d = 2.0 * u_radius * (size * lookUp(u_distance_table, g).r + excess.x + excess.y);
    error = min(0.0001 * size, 0.0002) * d;
    return d;
}

vec3 toCoords(vec3 a)
{
    bool flip = a.z < 0.0;
    vec3 b = abs(flip ? a.yxz : a) / u_radius;
    float height = 0.5 * b.z, e = exp(height);

    // Seen from halfway up, the problem is symmetric in x and y.
    vec3 t = vec3(0.5 * b.x * e, 0.5 * b.y / e, accurateSinh(vec3(height)).z);
    float far = sinh(farAway(height));
    vec2 excess = log(max(t.xy / far, 1.0));
    t.xy = min(t.xy, far);

    vec3 g = vec3(arsinh(t).xy, height), start;
#ifdef METRIC_IS_NORM
    vec3 v = lookUp(u_start_table, g).xyz * vec3(g.xy, length(g));
#else
    // The table would make metrics that aren't norms take over ten seconds to compile.
    vec3 v = solGuess(g, t);
#endif
    v = solve(t, max(v, 1e-15), start);
    start *= 2.0 * u_radius * (length(v) + excess.x + excess.y) / length(start);
    if (flip) start = vec3(start.yx, -start.z);
    return mix(start, -start, bvec3(a.x < 0.0, a.y < 0.0, false));
}

vec3 scale(float k, vec3 a)
{
    float e = exp(a.z / u_radius);
    return k == -1.0 ? vec3(-a.x * e, -a.y / e, -a.z) : fromCoords(k * toCoords(a));
}
