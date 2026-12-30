// Space rippled along x.
//
// Define metric() instead of norm() when distance also depends on where the points are.
// It is slower than a norm. It must satisfy:
//   metric(a, b) is 0 only when a == b, and positive otherwise
//   metric(a, b) == metric(b, a)
//   metric(a, c) <= metric(a, b) + metric(b, c)
//
// Warping space with a one-to-one function and measuring there always gives a valid metric.
vec3 f(vec3 p)
{
    p.z += 0.5 * sin(2.0 * p.x);
    return p;
}

float metric(vec3 a, vec3 b) { return distance(f(a), f(b)); }
