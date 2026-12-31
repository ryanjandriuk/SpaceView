#define SPACE_IS_FLAT

bool contains(vec3 a) { return true; }

vec3 add(vec3 a, vec3 b) { return a + b; }
vec3 scale(float k, vec3 a) { return k * a; }

vec3 fromCoords(vec3 c) { return c; }
vec3 toCoords(vec3 a) { return a; }
