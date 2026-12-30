uniform vec2 u_resolution;
uniform vec3 u_cam_pos;
uniform mat3 u_camera;
uniform float u_focal_length;

out vec4 frag_color;

const int MAX_STEPS = 200;
const float MAX_DIST = 100.0;
const float HIT_DIST = 0.00001;
const float NEAR_HIT_DIST = 0.01;

const vec3 BACKGROUND = vec3(1.0);
const vec3 SURFACE_COLOR = vec3(0.35, 0.55, 0.8);
const vec3 LIGHT_DIR = normalize(vec3(-0.6, -0.4, 0.7));
const float AMBIENT = 0.2;

// xyz = center, w = radius
const vec4 SPHERES[5] = vec4[5](
    vec4(4.0, 2.0, -1.0, 1.0),
    vec4(4.0, 3.0, 1.0, 0.9),
    vec4(4.0, -3.0, 2.0, 1.1),
    vec4(3.0, 0.0, 0.0, 0.8),
    vec4(4.4, 0.0, 1.5, 0.65)
);

vec3 g_centers[SPHERES.length()];

float distanceBetween(vec3 a, vec3 b)
{
#ifdef METRIC_IS_NORM
    return norm(toCoords(add(b, scale(-1.0, a))));
#else
    return metric(toCoords(a), toCoords(b));
#endif
}

float safeStep(vec3 origin, vec3 v, float t, vec3 p, float dist, inout float rate)
{
    float dt = dist * rate;
    float len = 0.0;
    for (int i = 0; i < 32; i++)
    {
        vec3 q = ray(origin, v, t + dt);
        if (contains(q))
        {
            len = distanceBetween(p, q);
            if (len <= dist * 1.001 + HIT_DIST) break;
            dt *= clamp(dist / len, 0.1, 0.9);
        }
        else dt *= 0.5;
    }
    rate = dt / max(len, 0.1 * dist);
    return dt;
}

float sceneDistance(vec3 p)
{
    float d = MAX_DIST;
    for (int i = 0; i < SPHERES.length(); i++)
        d = min(d, distanceBetween(p, g_centers[i]) - SPHERES[i].w);
    return d;
}

vec3 surfaceNormal(vec3 p)
{
    const float h = 0.002;
    vec3 gradient;
    for (int i = 0; i < 3; i++)
    {
        vec3 axis = vec3(0.0);
        axis[i] = 1.0;
        gradient[i] = sceneDistance(ray(p, axis, h)) - sceneDistance(ray(p, -axis, h));
    }
    return gradient / max(length(gradient), 1e-9);
}

vec3 shade(vec3 p)
{
    float light = max(dot(surfaceNormal(p), LIGHT_DIR), 0.0);
    return SURFACE_COLOR * (AMBIENT + (1.0 - AMBIENT) * light);
}

vec3 rayMarch(vec3 origin, vec3 v)
{
    vec3 p = origin;
    float dist = MAX_DIST;
    float t = 0.0;
    float rate = 0.01 / max(distanceBetween(origin, ray(origin, v, 0.01)), 1e-6);
    for (int i = 0; i < MAX_STEPS; i++)
    {
        p = ray(origin, v, t);
        if (!contains(p)) return BACKGROUND;
        dist = sceneDistance(p);
        if (dist < HIT_DIST) break;
        if (distanceBetween(origin, p) > MAX_DIST) return BACKGROUND;

        float next = t + safeStep(origin, v, t, p, dist, rate);
        if (next == t) break;
        t = next;
    }

    return dist < NEAR_HIT_DIST ? shade(p) : BACKGROUND;
}

void main()
{
    for (int i = 0; i < SPHERES.length(); i++)
        g_centers[i] = fromCoords(SPHERES[i].xyz);

    vec2 uv = (gl_FragCoord.xy * 2.0 - u_resolution) / u_resolution.y;
    vec3 view = u_camera * vec3(u_focal_length, uv);
    frag_color = vec4(rayMarch(fromCoords(u_cam_pos), normalize(view)), 1.0);
}
