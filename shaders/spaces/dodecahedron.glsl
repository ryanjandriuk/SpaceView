float norm(vec3 v)
{
    const float PHI = 1.618034; // golden ratio
    v = abs(v);
    vec3 d = v.yzx + PHI * v.zxy;
    return max(d.x, max(d.y, d.z)) / sqrt(1.0 + PHI * PHI);
}
