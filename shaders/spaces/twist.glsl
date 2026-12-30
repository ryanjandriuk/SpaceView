// A metric that is not a norm: distances depend on where you are, not just the difference.
// Any one-to-one map f gives a valid metric this way.
vec3 f(vec3 p)
{
    float angle = 0.35 * p.x;
    float c = cos(angle), s = sin(angle);
    return vec3(p.x, c * p.y - s * p.z, s * p.y + c * p.z);
}

float metric(vec3 a, vec3 b) { return distance(f(a), f(b)); }
