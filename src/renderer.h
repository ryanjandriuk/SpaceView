#pragma once

#include "camera.h"
#include "config.h"
#include <glad/glad.h>

struct Parameters
{
    float p = START_P;
    float radius = START_RADIUS;
    float fiber = START_FIBER;
};

void SetParameters(GLuint program, const Parameters& parameters);
void Render(GLuint program, const Camera& camera, int width, int height);

GLuint CreateMoveFramebuffer();
void Move(GLuint program, GLuint framebuffer, Camera& camera, float forward, float right, float up);
