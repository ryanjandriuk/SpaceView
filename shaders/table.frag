uniform int u_table;
uniform int u_layer;
uniform int u_size;

out vec4 entry;

void main() { entry = tableEntry(u_table, vec3(gl_FragCoord.xy - 0.5, u_layer) / float(u_size - 1)); }
