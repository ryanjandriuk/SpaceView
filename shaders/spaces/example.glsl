// Each component is a speed between -1 and 1, added as in special relativity.

// Moving never turns the camera. Leave this out if the order of adding matters.
#define SPACE_IS_FLAT

// Which triples of numbers are points. Rays stop when they leave the space.
bool contains(vec3 a) { return all(lessThan(abs(a), vec3(1.0))); }

vec3 add(vec3 a, vec3 b) { return (a + b) / (1.0 + a * b); }
vec3 scale(float k, vec3 a) { return tanh(k * atanh(a)); }

// Convert a point from and to three ordinary numbers, its coordinates.
// They must satisfy:
//   fromCoords(toCoords(a)) == a
//   scale(k, a) == fromCoords(k * toCoords(a))
//   add(scale(-1.0, a), add(a, b)) == b
// The order of adding can matter. In curved spaces it does.
vec3 fromCoords(vec3 c) { return tanh(0.2 * c); }
vec3 toCoords(vec3 a) { return atanh(a) / 0.2; }
