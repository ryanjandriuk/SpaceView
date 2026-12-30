// The app prepends #version and the active file from shaders/spaces/.
// SPACE_IS_NORM is defined when that file provides norm(v) rather than metric(a, b).

uniform vec2 u_resolution;
uniform vec3 u_cam_pos;
uniform float u_focal_length;

out vec4 frag_color;

const int MAX_STEPS = 200;
const float MAX_DIST = 100.0;
const float HIT_DIST = 0.00001;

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

vec3 rayMarch(vec3 origin, vec3 dir)
{
    float t = 0.0;
    for (int i = 0; i < MAX_STEPS; i++)
    {
        vec3 p = origin + t * dir;
        float dist = sceneDistance(p);
        if (dist < HIT_DIST || metric(origin, p) > MAX_DIST) break;
        t += advance(p, dir, dist);
    }

    float end_dist = metric(origin, origin + t * dir);
    if (end_dist > MAX_DIST) return vec3(1.0);
    return vec3(end_dist * end_dist / 100.0);
}

void main()
{
    // +x is forward, +y is right, +z is up
    vec2 uv = (gl_FragCoord.xy * 2.0 - u_resolution) / u_resolution.y;
    frag_color = vec4(rayMarch(u_cam_pos, rayDirection(vec3(u_focal_length, uv))), 1.0);
}
