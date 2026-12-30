float norm(vec3 v)
{
    v = abs(v);
    return v.x + v.y + v.z;
}
