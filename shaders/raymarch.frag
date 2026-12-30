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
const float LIGHT_GLOW = 4.0;
const float AMBIENT = 0.08;

vec3 g_lights[LIGHTS.length()];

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

float sceneDistance(vec3 p)
{
    float d = scene(p);
    for (int i = 0; i < LIGHTS.length(); i++) d = min(d, distanceBetween(p, g_lights[i]) - LIGHTS[i].radius);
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

int lightAt(vec3 p)
{
    int nearest = -1;
    float nearest_dist = NEAR_HIT_DIST;
    for (int i = 0; i < LIGHTS.length(); i++)
    {
        float d = distanceBetween(p, g_lights[i]) - LIGHTS[i].radius;
        if (d < nearest_dist)
        {
            nearest = i;
            nearest_dist = d;
        }
    }
    return nearest;
}

vec3 aimAt(vec3 p, vec3 target)
{
    vec3 d = toCoords(add(scale(-1.0, p), target));
    for (int i = 0; i < 16; i++)
    {
        float t = length(d);
        vec3 miss = target - ray(p, d / t, t);
        d += miss;
        if (length(miss) < 0.001) break;
    }
    return normalize(d);
}

vec3 lightReaching(vec3 p, vec3 normal)
{
    vec3 total = vec3(0.0);
    for (int i = 0; i < LIGHTS.length(); i++)
    {
        vec3 v = aimAt(p, g_lights[i]);
        float facing = dot(normal, v);
        vec3 hit;
        float t;
        if (facing <= 0.0 || !march(p, v, hit, t) || lightAt(hit) != i) continue;

        float d = distanceBetween(p, g_lights[i]);
        total += facing * LIGHTS[i].power / (d * d) * LIGHTS[i].color;
    }
    return total;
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

        int light = lightAt(p);
        if (light >= 0) return color + weight * LIGHT_GLOW * LIGHTS[light].color;

        vec3 normal = surfaceNormal(p);

        v = reflect(directionAt(origin, v, t, p), normal);
        bool lifted = liftOff(p, normal);
        vec3 received = lifted ? lightReaching(p, normal) : vec3(0.0);
        color += weight * (1.0 - REFLECTIVITY) * SURFACE_COLOR * (AMBIENT + received);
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

    for (int i = 0; i < LIGHTS.length(); i++) g_lights[i] = fromCoords(LIGHTS[i].center);

    vec2 uv = (gl_FragCoord.xy * 2.0 - u_resolution) / u_resolution.y;
    vec3 view = u_camera * vec3(u_focal_length, uv);
    vec3 color = trace(fromCoords(u_cam_pos), normalize(view));
    frag_color = vec4(pow(1.0 - exp(-color), vec3(1.0 / 2.2)), 1.0);
}
