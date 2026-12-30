vec3 cubeRoot(vec3 a) { return sign(a) * pow(abs(a), vec3(1.0 / 3.0)); }

bool contains(vec3 a) { return true; }

vec3 add(vec3 a, vec3 b) { return cubeRoot(a * a * a + b * b * b); }
vec3 scale(float k, vec3 a) { return cubeRoot(vec3(k)) * a; }

vec3 fromCoords(vec3 c) { return cubeRoot(c); }
vec3 toCoords(vec3 a) { return a * a * a; }
