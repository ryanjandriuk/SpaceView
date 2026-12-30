// The app prepends #version and the active file from shaders/spaces/.
// SPACE_IS_NORM is defined when that file provides norm(v) rather than metric(a, b).

uniform vec2 u_resolution;
uniform vec3 u_cam_pos;
uniform mat3 u_camera; // columns: forward, right, up
uniform float u_focal_length;

out vec4 frag_color;

const int MAX_STEPS = 200;
const float MAX_DIST = 100.0;
const float HIT_DIST = 0.00001;
const float NEAR_HIT_DIST = 0.01;

const vec3 BACKGROUND = vec3(1.0);
const vec3 SURFACE_COLOR = vec3(0.35, 0.55, 0.8);
const vec3 LIGHT_DIR = normalize(vec3(-0.6, -0.4, 0.7)); // toward the light
const float AMBIENT = 0.2;

// xyz = center, w = radius
const vec4 SPHERES[5] = vec4[5](
    vec4(4.0, 2.0, -1.0, 1.0),
    vec4(4.0, 3.0, 1.0, 0.9),
    vec4(4.0, -3.0, 2.0, 1.1),
    vec4(3.0, 0.0, 0.0, 0.8),
    vec4(4.4, 0.0, 1.5, 0.65)
);

#ifdef SPACE_IS_NORM

float metric(vec3 a, vec3 b) { return norm(b - a); }

vec3 rayDirection(vec3 v) { return v / norm(v); }

// The direction has unit norm, so distance and ray parameter are the same.
float advance(vec3 p, vec3 dir, float dist) { return dist; }

#else

vec3 rayDirection(vec3 v) { return normalize(v); }

// Convert a distance into a ray parameter: estimate from the local speed, then shrink
// until the step stays inside the ball of radius dist, which is known to be empty.
float advance(vec3 p, vec3 dir, float dist)
{
    const float h = 0.01;
    float t = min(dist * h / max(metric(p, p + h * dir), 1e-6), MAX_DIST);
    for (int i = 0; i < 16 && metric(p, p + t * dir) > dist * 1.001; i++)
        t *= 0.7;
    return t;
}

#endif

float sceneDistance(vec3 p)
{
    float d = MAX_DIST;
    for (int i = 0; i < SPHERES.length(); i++)
        d = min(d, metric(p, SPHERES[i].xyz) - SPHERES[i].w);
    return d;
}

// The scene distance grows fastest straight away from the surface, in every space.
vec3 surfaceNormal(vec3 p)
{
    const vec2 h = vec2(0.002, 0.0);
    vec3 gradient = vec3(
        sceneDistance(p + h.xyy) - sceneDistance(p - h.xyy),
        sceneDistance(p + h.yxy) - sceneDistance(p - h.yxy),
        sceneDistance(p + h.yyx) - sceneDistance(p - h.yyx)
    );
    return gradient / max(length(gradient), 1e-9);
}

vec3 shade(vec3 p)
{
    float light = max(dot(surfaceNormal(p), LIGHT_DIR), 0.0);
    return SURFACE_COLOR * (AMBIENT + (1.0 - AMBIENT) * light);
}

vec3 rayMarch(vec3 origin, vec3 dir)
{
    vec3 p = origin;
    float dist = MAX_DIST;
    float t = 0.0;
    for (int i = 0; i < MAX_STEPS; i++)
    {
        p = origin + t * dir;
        dist = sceneDistance(p);
        if (dist < HIT_DIST) break;
        if (metric(origin, p) > MAX_DIST) return BACKGROUND;
        t += advance(p, dir, dist);
    }

    // Rays that skim an edge can run out of steps just short of the surface.
    return dist < NEAR_HIT_DIST ? shade(p) : BACKGROUND;
}

void main()
{
    vec2 uv = (gl_FragCoord.xy * 2.0 - u_resolution) / u_resolution.y;
    vec3 view = u_camera * vec3(u_focal_length, uv);
    frag_color = vec4(rayMarch(u_cam_pos, rayDirection(view)), 1.0);
}
