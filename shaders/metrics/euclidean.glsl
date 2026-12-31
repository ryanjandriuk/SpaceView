// Lets Sol look distances up in a table, and geodesic rays skip measuring their steps.
#define METRIC_IS_LENGTH
float norm(vec3 v) { return length(v); }
