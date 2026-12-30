// Each component is a speed between -1 and 1, added as in special relativity.

// Which triples of numbers are vectors. Rays stop when they leave the space.
bool contains(vec3 a) { return all(lessThan(abs(a), vec3(1.0))); }

vec3 add(vec3 a, vec3 b) { return (a + b) / (1.0 + a * b); }
vec3 scale(float k, vec3 a) { return tanh(k * atanh(a)); }

// Convert a vector from and to three ordinary numbers, its coordinates.
// Coordinates must turn adding and scaling into ordinary arithmetic:
//   toCoords(fromCoords(c)) == c
//   toCoords(add(a, b)) == toCoords(a) + toCoords(b)
//   toCoords(scale(k, a)) == k * toCoords(a)
vec3 fromCoords(vec3 c) { return tanh(0.2 * c); }
vec3 toCoords(vec3 a) { return atanh(a) / 0.2; }
