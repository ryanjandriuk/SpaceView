// The Heisenberg group: walking around a loop in x and y climbs z by the enclosed area over the radius.
uniform float u_radius;

// Some drivers let NaN pass the length test, and light aimed along curved rays can produce it.
bool contains(vec3 a) { return !any(isnan(a)) && length(a) < 1e6; }

vec3 fromCoords(vec3 c)
{
    float turn = c.z / u_radius, tt = turn * turn;
    float s, d, e; // sin(x)/x, (1 - cos(x))/x, (x - sin(x))/x^2
    if (abs(turn) < 1.0)
    {
        e = turn * (1.0 / 6.0 - tt * (1.0 / 120.0 - tt * (1.0 / 5040.0 - tt / 362880.0)));
        d = turn * (0.5 - tt * (1.0 / 24.0 - tt * (1.0 / 720.0 - tt * (1.0 / 40320.0 - tt / 3628800.0))));
        s = 1.0 - turn * e;
    }
    else
    {
        s = sin(turn) / turn;
        d = (1.0 - cos(turn)) / turn;
        e = (1.0 - s) / turn;
    }
    return vec3(s * c.xy + d * vec2(-c.y, c.x), c.z + dot(c.xy, c.xy) / (2.0 * u_radius) * e);
}

vec3 toCoords(vec3 a)
{
    const float PI = 3.14159265;
    float height = abs(a.z) / (2.0 * PI * u_radius);
    // Points high on the axis have a whole ring of shortest geodesics: pick one.
    if (height > 0.99 && length(a.xy) < 1e-6 * u_radius) a.xy = vec2(1e-6 * u_radius, 0.0);
    float k = max(dot(a.xy, a.xy) / (4.0 * PI * PI * u_radius * u_radius), 1e-30);

    // Half the turn of the shortest geodesic is PI * g, with g the only root in [0, 1) of g * (1 + k * u) = height.
    // Near the axis g rounds to 1, so its gap to 1 is tracked separately.
    float b = height - 1.0;
    float gap = max(-b, 0.0) + sqrt(0.5 * k / (abs(b) + pow(0.5 * k, 1.0 / 3.0)));
    gap = clamp(gap, 1.0 - height / (1.0 + 3.29 * k), 1.0);
    float g = 1.0 - gap;
    for (int i = 0; i < 2; i++)
    {
        float x = g * g, e = 1.0 / (gap * (1.0 + g));
        float u = 2.0 * e * e + 1.2898681 + x * (0.3292908 + x * (0.1041080 + x * (0.0322405 + x * (0.0112137 + x * (0.0009282 + x * 0.0022836)))));
        float du = 4.0 * e * e * e + 0.3292908 + x * (0.2082160 + x * (0.0967214 + x * (0.0448547 + x * (0.0046411 + x * 0.0137015))));
        float ddu = 12.0 * e * e * e * e + 0.2082160 + x * (0.1934429 + x * (0.1345641 + x * (0.0185645 + x * 0.0685075)));
        float f = g * (1.0 + k * u) - height;
        float df = 1.0 + k * (u + 2.0 * x * du);
        float ddf = k * g * (6.0 * du + 4.0 * x * ddu);
        float d = clamp(f * df / max(df * df - 0.5 * f * ddf, 0.25 * df * df), -0.75 * gap, g);
        g -= d;
        gap += d;
    }

    // stretch is x / tan(x) at x = PI * g.
    float x = g * g;
    float stretch = 1.0 - 2.0 * x / (gap * (1.0 + g))
        - x * (1.2898681 + x * (0.1646454 + x * (0.0347027 + x * (0.0080601 + x * (0.0022427 + x * (0.0001547 + x * 0.0003262))))));
    float turn = a.z < 0.0 ? -PI * g : PI * g;
    return vec3(stretch * a.xy + turn * vec2(a.y, -a.x), 2.0 * u_radius * turn);
}

vec3 add(vec3 a, vec3 b)
{
    vec2 c = a.xy + b.xy;
    return vec3(c, a.z + b.z + (a.x * c.y - a.y * c.x) / (2.0 * u_radius));
}

vec3 scale(float k, vec3 a) { return k == -1.0 ? -a : fromCoords(k * toCoords(a)); }
