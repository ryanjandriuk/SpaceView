float norm(vec3 v)
{
    v = sqrt(abs(v));
    float s = v.x + v.y + v.z;
    return s * s;
}
