#pragma once

#include "config.h"

struct Camera
{
    float pos[3] = { 0, 0, 0 };
    float yaw = 0;
    float pitch = 0;
    float focal_length = START_FOCAL_LENGTH;
    float frame[3][3] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
    float axes[3][3];

    Camera();
    void Turn(float yaw_delta, float pitch_delta);
    void SetFrame(const float new_frame[3][3]);
    void Level();
};
