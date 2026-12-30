vec3 ray(vec3 origin, vec3 v, float t) { return origin + t * v - vec3(0.0, 0.0, 0.05 * t * t); }
