bool contains(vec3 a) { return a.x > 0.0 && a.y > 0.0 && a.z > 0.0; }

vec3 add(vec3 a, vec3 b) { return a * b; }
vec3 scale(float k, vec3 a) { return pow(a, vec3(k)); }

const float BASE = 1.5;
vec3 fromCoords(vec3 c) { return pow(vec3(BASE), c); }
vec3 toCoords(vec3 a) { return log(a) / log(BASE); }
