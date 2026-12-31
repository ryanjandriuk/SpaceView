#define RAYS_ARE_GEODESIC
vec3 ray(vec3 origin, vec3 v, float t) { return add(origin, fromCoords(t * v)); }
