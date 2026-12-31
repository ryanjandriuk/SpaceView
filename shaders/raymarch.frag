uniform vec2 u_resolution;
uniform vec3 u_cam_pos;
uniform mat3 u_camera;
uniform float u_focal_length;
uniform bool u_moving;
uniform vec3 u_step;
uniform mat3 u_frame;

out vec4 frag_color;

vec3 g_lights[LIGHTS.length()];

// Moves p along the ray by at most dist, and returns how far it went. slack is how far off quick distances can be.
float advance(vec3 origin, vec3 v, float dist, float slack, inout float t, inout float rate, inout vec3 p)
{
#if defined(RAYS_ARE_GEODESIC) && defined(METRIC_IS_LENGTH)
    t += dist;
    p = ray(origin, v, t);
    return dist;
#else
    if (rate == 0.0) rate = 0.01 / max(distanceBetween(origin, ray(origin, v, 0.01)), 1e-6);
    vec3 q = p;
    float len;
    float dt = dist * rate;
    for (int i = 0; i < MAX_STEP_TRIES; i++)
    {
        q = ray(origin, v, t + dt);
        len = 0.0;
        if (contains(q))
        {
            len = quickDistanceBetween(p, q);
            if (len <= dist * 1.001 + HIT_DIST + slack) break;
            dt *= clamp(dist / len, 0.1, 0.9);
        }
        else dt *= 0.5;
    }
    rate = dt / max(len, 0.1 * dist);
    t += dt;
    p = q;
    return len;
#endif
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

float lightDistance(vec3 p)
{
    float d = 1e30;
    for (int i = 0; i < LIGHTS.length(); i++) d = min(d, distanceBetween(p, g_lights[i]) - LIGHTS[i].radius);
    return d;
}

float sceneDistance(vec3 p) { return min(scene(p), lightDistance(p)); }

// lights is a distance the lights are known to be beyond. They are only measured when it's too short to rule them out.
float quickSceneDistance(vec3 p, inout float lights, out float error)
{
#ifdef QUICK_DISTANCES
    g_quick = true;
    g_error = 0.0;
#endif
    float d = scene(p);
    if (lights < d) lights = lightDistance(p);
    error = 0.0;
#ifdef QUICK_DISTANCES
    g_quick = false;
    error = g_error;
#endif
    return min(d, lights);
}

vec3 surfaceNormal(vec3 p)
{
    const float h = 0.002;
    const vec3 CORNERS[] = vec3[](vec3(1.0, -1.0, -1.0), vec3(-1.0, 1.0, -1.0), vec3(-1.0, -1.0, 1.0), vec3(1.0, 1.0, 1.0));
    vec3 gradient = vec3(0.0);
    for (int i = 0; i < 4; i++) gradient += CORNERS[i] * scene(ray(p, CORNERS[i], h));
    return gradient / max(length(gradient), 1e-9);
}

// Stops within the given number of pixels of a surface. near is how far that is.
bool march(vec3 origin, vec3 v, float pixels, out vec3 p, out float t, out float near)
{
    float rate = 0.0;
    float travelled = 0.0, lights = 0.0;
    p = origin;
    t = 0.0;
    near = NEAR_HIT_DIST;
    for (int i = 0; i < MAX_STEPS; i++)
    {
        if (travelled > MAX_DIST || !contains(p)) return false;

        float error, dist = quickSceneDistance(p, lights, error);
        float reach = max(HIT_DIST, pixels * travelled / u_resolution.y);
        near = max(NEAR_HIT_DIST, reach);
        // Just off a surface, a quick distance can be too rough to tell whether the ray has left it.
        if ((travelled < 0.1 ? dist + error : dist) < reach) return true;

        dist = max(dist - error, reach);
        float len = advance(origin, v, dist, error, t, rate, p);
        if (len < 0.001 * dist) return false;
        travelled += len;
        lights -= len;
    }
    return sceneDistance(p) < NEAR_HIT_DIST;
}

bool liftOff(inout vec3 p, vec3 normal)
{
    float height = LIFT_DIST;
    for (int i = 0; i < MAX_LIFT_TRIES; i++)
    {
        vec3 q = ray(p, normal, height);
        if (!contains(q)) return false;
        if (scene(q) > LIFT_DIST)
        {
            p = q;
            return true;
        }
        height *= 2.0;
    }
    return false;
}

int lightAt(vec3 p, float nearest_dist)
{
    int nearest = -1;
    for (int i = 0; i < LIGHTS.length(); i++)
    {
        float d = quickDistanceBetween(p, g_lights[i]) - LIGHTS[i].radius;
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
#ifndef RAYS_ARE_GEODESIC
    vec3 best = d;
    float least = 1e30;
    for (int i = 0; i < MAX_AIM_TRIES; i++)
    {
        float t = length(d);
        vec3 miss = target - ray(p, d / t, t);
        float size = length(miss);
        if (!(size < least)) break; // also stops on NaN
        best = d;
        least = size;
        d += miss;
        if (size < AIM_TOLERANCE) return normalize(d);
    }
    d = best;
#endif
    return normalize(d);
}

vec3 lightReaching(vec3 p, vec3 normal, float weight)
{
    vec3 total = vec3(0.0);
    for (int i = 0; i < LIGHTS.length(); i++)
    {
        vec3 v = aimAt(p, g_lights[i]);
        float facing = dot(normal, v);
        if (facing <= 0.0) continue;

        float d = quickDistanceBetween(p, g_lights[i]);
        float strength = facing * LIGHTS[i].power / (d * d);
        vec3 hit;
        float t, near;
        if (strength * weight < MIN_LIGHT || !march(p, v, LATER_PIXELS, hit, t, near) || lightAt(hit, near) != i) continue;

        total += strength * LIGHTS[i].color;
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
        float t, near;
        if (!march(origin, v, i == 0 ? FIRST_PIXELS : LATER_PIXELS, p, t, near)) return color + weight * BACKGROUND;

        int light = lightAt(p, near);
        if (light >= 0) return color + weight * LIGHT_GLOW * LIGHTS[light].color;

        vec3 normal = surfaceNormal(p);

        v = reflect(directionAt(origin, v, t, p), normal);
        bool lifted = liftOff(p, normal);
        vec3 received = lifted ? lightReaching(p, normal, weight) : vec3(0.0);
        color += weight * (1.0 - REFLECTIVITY) * SURFACE_COLOR * (AMBIENT + received);
        weight *= REFLECTIVITY;
        if (!lifted) break;
        origin = p;
    }
    return color / (1.0 - weight);
}

// Carries direction v along the geodesic from one point to another, without turning it (a pole ladder).
vec3 carried(vec3 from, vec3 middle, vec3 to, vec3 v)
{
#ifdef SPACE_IS_FLAT
    return v;
#else
    const float SIZE = 0.1; // larger is less exact, smaller loses precision
    vec3 tip = add(from, fromCoords(SIZE * v));
    vec3 across = add(tip, fromCoords(2.0 * toCoords(add(scale(-1.0, tip), middle))));
    return toCoords(add(scale(-1.0, to), across)) / -SIZE;
#endif
}

vec3 movedCamera(int pixel)
{
    vec3 from = fromCoords(u_cam_pos);
    vec3 to = add(from, fromCoords(u_step));
    bool inside = contains(from) && contains(to);
    if (pixel == 0) return inside ? toCoords(to) : u_cam_pos + u_step;

    vec3 axis = u_frame[pixel - 1];
    return inside ? carried(from, add(from, fromCoords(0.5 * u_step)), to, axis) : axis;
}

void main()
{
    if (u_moving)
    {
        frag_color = vec4(movedCamera(int(gl_FragCoord.x)), 1.0);
        return;
    }

    for (int i = 0; i < LIGHTS.length(); i++) g_lights[i] = fromCoords(LIGHTS[i].center);

    vec2 uv = (gl_FragCoord.xy * 2.0 - u_resolution) / u_resolution.y;
    vec3 view = u_camera * vec3(u_focal_length, uv);
    vec3 color = trace(fromCoords(u_cam_pos), normalize(view));
    frag_color = vec4(pow(1.0 - exp(-color), vec3(1.0 / 2.2)), 1.0);
}
