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
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) axes[i][j] = turned[i][0] * frame[0][j] + turned[i][1] * frame[1][j] + turned[i][2] * frame[2][j];
}

void Camera::SetFrame(const float new_frame[3][3])
{
    float next[3][3];
    for (int i = 0; i < 3; i++)
    {
        std::copy(new_frame[i], new_frame[i] + 3, next[i]);
        for (int k = 0; k < i; k++)
        {
            float along = next[i][0] * next[k][0] + next[i][1] * next[k][1] + next[i][2] * next[k][2];
            for (int j = 0; j < 3; j++) next[i][j] -= along * next[k][j];
        }
        float length = std::hypot(next[i][0], next[i][1], next[i][2]);
        if (!(length > 0.5f)) return; // also stops on NaN
        for (int j = 0; j < 3; j++) next[i][j] /= length;
    }
    std::copy(&next[0][0], &next[0][0] + 9, &frame[0][0]);
    Turn(0, 0);
}

void Camera::Level()
{
    yaw = std::atan2(axes[0][1], axes[0][0]);
    pitch = std::asin(std::clamp(axes[0][2], -1.0f, 1.0f));
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) frame[i][j] = i == j ? 1.0f : 0.0f;
    Turn(0, 0);
}
