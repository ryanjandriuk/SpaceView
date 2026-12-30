// p = 1 is taxicab, 2 is euclidean, and large p approaches chebyshev.
// Below 1 it breaks the triangle inequality, so the marcher can overshoot surfaces.
uniform float u_p;

float norm(vec3 v)
{
    v = abs(v);
    float largest = max(v.x, max(v.y, v.z));
    if (largest == 0.0) return 0.0;

    // Dividing by the largest component keeps pow() from overflowing.
    v = pow(v / largest, vec3(u_p));
    return largest * pow(v.x + v.y + v.z, 1.0 / u_p);
}
