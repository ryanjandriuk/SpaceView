#include "camera.h"
#include <algorithm>
#include <cmath>

Camera::Camera() { Turn(0, 0); }

void Camera::Turn(float yaw_delta, float pitch_delta)
{
    yaw += yaw_delta;
    pitch = std::clamp(pitch + pitch_delta, -MAX_PITCH, MAX_PITCH);

    float cy = std::cos(yaw), sy = std::sin(yaw);
    float cp = std::cos(pitch), sp = std::sin(pitch);
    float turned[3][3] = { { cp * cy, cp * sy, sp }, { -sy, cy, 0 }, { -sp * cy, -sp * sy, cp } };
    std::copy(&turned[0][0], &turned[0][0] + 9, &axes[0][0]);
}
