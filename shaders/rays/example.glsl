// Light that twists around the x axis.
//
// Returns where light is after leaving origin in direction v, for a parameter t.
//   ray(origin, v, 0.0) must be origin, and light must start out in the direction v.
//   v is a velocity. Its length is 1 at the camera, but can change after a reflection.
//   t doesn't have to measure distance. The marcher works out how far each step goes.
//   Rays shouldn't double back sharply, or a step can jump over something.
//
// The vector space's add, scale, fromCoords and toCoords are available.
vec3 ray(vec3 origin, vec3 v, float t)
{
    float angle = 0.1 * t;
    float c = cos(angle), s = sin(angle);
    return origin + t * vec3(v.x, c * v.y - s * v.z, s * v.y + c * v.z);
}
