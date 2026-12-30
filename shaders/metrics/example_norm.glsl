// A cube with rounded edges.
//
// Define norm() when distance depends only on the difference between two points.
// The app uses norm(b - a) as the distance. It must satisfy:
//   norm(v) is 0 only when v is zero, and positive otherwise
//   norm(k * v) == abs(k) * norm(v)
//   norm(a + b) <= norm(a) + norm(b)
//
// For a value that Q and E can change, declare "uniform float u_p;" as lp.glsl does.
float norm(vec3 v)
{
    v *= v;
    return pow(dot(v, v), 0.25);
}
