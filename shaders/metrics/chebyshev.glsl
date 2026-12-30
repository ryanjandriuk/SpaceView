float norm(vec3 v)
{
    v = abs(v);
    return max(v.x, max(v.y, v.z));
}
