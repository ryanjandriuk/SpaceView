const int MAX_STEPS = 1000;
const int MAX_STEP_TRIES = 32;
const float MAX_DIST = 100.0; // spherical sets its own
const float HIT_DIST = 0.00001;
const float NEAR_HIT_DIST = 0.01;

const int MAX_BOUNCES = 4;
const float REFLECTIVITY = 0.4; // must be below 1
const float LIFT_DIST = 0.001;
const int MAX_LIFT_TRIES = 10;

const int MAX_AIM_TRIES = 16;
const float AIM_TOLERANCE = 0.001;
const float LIGHT_GLOW = 4.0;
const float AMBIENT = 0.08;

const vec3 BACKGROUND = vec3(0.004, 0.004, 0.007);
const vec3 SURFACE_COLOR = vec3(0.15, 0.32, 0.7);
