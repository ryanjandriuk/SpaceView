uniform vec2 u_resolution;
uniform vec3 u_cam_pos;
uniform mat3 u_camera;
uniform float u_focal_length;
uniform bool u_moving;
uniform vec3 u_step;

out vec4 frag_color;

#ifndef MAX_DIST
#define MAX_DIST 100.0
#endif

const int MAX_STEPS = 1000;
const float HIT_DIST = 0.00001;
const float NEAR_HIT_DIST = 0.01;
const float LIFT_DIST = 0.001;
const int MAX_BOUNCES = 4;
const float REFLECTIVITY = 0.4;

const vec3 BACKGROUND = vec3(0.004, 0.004, 0.007);
const vec3 SURFACE_COLOR = vec3(0.15, 0.32, 0.7);
const vec3 LIGHT_COLOR = vec3(1.0, 0.85, 0.6);
const float LIGHT_GLOW = 4.0;
const float LIGHT_POWER = 8.0;
const float AMBIENT = 0.08;

// xyz = center, w = radius
const vec4 LIGHT = vec4(1.6, -0.9, 1.0, 0.2);

vec3 g_light;

float scene(vec3 p);

float distanceBetween(vec3 a, vec3 b)
{
#ifdef METRIC_IS_NORM
    return norm(toCoords(add(b, scale(-1.0, a))));
#else
    return metric(toCoords(a), toCoords(b));
#endif
}

float safeStep(vec3 origin, vec3 v, float t, vec3 p, float dist, inout float rate, out float len)
{
    float dt = dist * rate;
    len = 0.0;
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

float sphere(vec3 p, vec3 center, float radius) { return distanceBetween(p, fromCoords(center)) - radius; }

vec3 directionAt(vec3 origin, vec3 v, float t, vec3 p)
{
    const float h = 0.01;
    mat3 frame;
    for (int i = 0; i < 3; i++)
    {
        vec3 axis = vec3(0.0);
        axis[i] = 1.0;
        frame[i] = ray(p, axis, h) - ray(p, -axis, h);
    }
    return inverse(frame) * (ray(origin, v, t + h) - ray(origin, v, t - h));
}

float distanceToLight(vec3 p) { return distanceBetween(p, g_light); }

float sceneDistance(vec3 p) { return min(scene(p), distanceToLight(p) - LIGHT.w); }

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

bool march(vec3 origin, vec3 v, out vec3 p, out float t)
{
    float dist = MAX_DIST;
    float rate = 0.01 / max(distanceBetween(origin, ray(origin, v, 0.01)), 1e-6);
    float travelled = 0.0;
    p = origin;
    t = 0.0;
    for (int i = 0; i < MAX_STEPS; i++)
    {
        p = ray(origin, v, t);
        if (!contains(p)) return false;
        dist = sceneDistance(p);
        if (dist < HIT_DIST) break;
        if (travelled > MAX_DIST) return false;

        float len;
        float next = t + safeStep(origin, v, t, p, dist, rate, len);
        if (next == t) break;
        if (len < 0.001 * dist) return false;
        t = next;
        travelled += len;
    }
    return dist < NEAR_HIT_DIST;
}

bool liftOff(inout vec3 p, vec3 normal)
{
    float height = LIFT_DIST;
    for (int i = 0; i < 10; i++)
    {
        vec3 q = ray(p, normal, height);
        if (!contains(q)) return false;
        if (sceneDistance(q) > LIFT_DIST)
        {
            p = q;
            return true;
        }
        height *= 2.0;
    }
    return false;
}

bool isLight(vec3 p) { return distanceToLight(p) - LIGHT.w < NEAR_HIT_DIST; }

vec3 aimAtLight(vec3 p)
{
    vec3 d = toCoords(add(scale(-1.0, p), g_light));
    for (int i = 0; i < 16; i++)
    {
        float t = length(d);
        vec3 miss = g_light - ray(p, d / t, t);
        d += miss;
        if (length(miss) < 0.001) break;
    }
    return normalize(d);
}

float brightness(vec3 p, vec3 normal)
{
    vec3 v = aimAtLight(p);
    float facing = dot(normal, v);
    vec3 hit;
    float t;
    if (facing <= 0.0 || !march(p, v, hit, t) || !isLight(hit)) return 0.0;

    float d = distanceToLight(p);
    return facing * LIGHT_POWER / (d * d);
}

vec3 trace(vec3 origin, vec3 v)
{
    vec3 color = vec3(0.0);
    float weight = 1.0;
    for (int i = 0; i <= MAX_BOUNCES; i++)
    {
        vec3 p;
        float t;
        if (!march(origin, v, p, t)) return color + weight * BACKGROUND;

        if (isLight(p)) return color + weight * LIGHT_GLOW * LIGHT_COLOR;

        vec3 normal = surfaceNormal(p);

        v = reflect(directionAt(origin, v, t, p), normal);
        bool lifted = liftOff(p, normal);
        float light = lifted ? brightness(p, normal) : 0.0;
        color += weight * (1.0 - REFLECTIVITY) * SURFACE_COLOR * (AMBIENT + light * LIGHT_COLOR);
        weight *= REFLECTIVITY;
        if (!lifted) break;
        origin = p;
    }
    return color / (1.0 - weight);
}

vec3 movedCamera()
{
    vec3 from = fromCoords(u_cam_pos);
    vec3 to = add(from, fromCoords(u_step));
    return contains(from) && contains(to) ? toCoords(to) : u_cam_pos + u_step;
}

void main()
{
    if (u_moving)
    {
        frag_color = vec4(movedCamera(), 1.0);
        return;
    }

    g_light = fromCoords(LIGHT.xyz);

    vec2 uv = (gl_FragCoord.xy * 2.0 - u_resolution) / u_resolution.y;
    vec3 view = u_camera * vec3(u_focal_length, uv);
    vec3 color = trace(fromCoords(u_cam_pos), normalize(view));
    frag_color = vec4(pow(1.0 - exp(-color), vec3(1.0 / 2.2)), 1.0);
}
