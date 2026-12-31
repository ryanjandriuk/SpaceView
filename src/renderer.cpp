#include "renderer.h"
#include <algorithm>

void SetParameters(GLuint program, const Parameters& parameters)
{
    glUseProgram(program);
    glUniform1f(glGetUniformLocation(program, "u_p"), parameters.p);
    glUniform1f(glGetUniformLocation(program, "u_radius"), parameters.radius);
    glUniform1f(glGetUniformLocation(program, "u_fiber"), parameters.fiber);
}

void Render(GLuint program, const Camera& camera, int width, int height)
{
    glViewport(0, 0, width, height);
    glUseProgram(program);
    glUniform2f(glGetUniformLocation(program, "u_resolution"), (float)width, (float)height);
    glUniform3fv(glGetUniformLocation(program, "u_cam_pos"), 1, camera.pos);
    glUniformMatrix3fv(glGetUniformLocation(program, "u_camera"), 1, GL_FALSE, &camera.axes[0][0]);
    glUniform1f(glGetUniformLocation(program, "u_focal_length"), camera.focal_length);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

GLuint CreateMoveFramebuffer()
{
    GLuint texture, framebuffer;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, 4, 1, 0, GL_RGBA, GL_FLOAT, nullptr);
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return framebuffer;
}

void Move(GLuint program, GLuint framebuffer, Camera& camera, float forward, float right, float up)
{
    if (!program || (forward == 0 && right == 0 && up == 0)) return;

    float step[3];
    for (int i = 0; i < 3; i++) step[i] = forward * camera.axes[0][i] + right * camera.axes[1][i] + up * camera.frame[2][i];

    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glViewport(0, 0, 4, 1);
    glUseProgram(program);
    glUniform1i(glGetUniformLocation(program, "u_moving"), GL_TRUE);
    glUniform3fv(glGetUniformLocation(program, "u_cam_pos"), 1, camera.pos);
    glUniform3fv(glGetUniformLocation(program, "u_step"), 1, step);
    glUniformMatrix3fv(glGetUniformLocation(program, "u_frame"), 1, GL_FALSE, &camera.frame[0][0]);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    float moved[4][3];
    glReadPixels(0, 0, 4, 1, GL_RGB, GL_FLOAT, moved);
    std::copy(moved[0], moved[0] + 3, camera.pos);
    camera.SetFrame(moved + 1);
    glUniform1i(glGetUniformLocation(program, "u_moving"), GL_FALSE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
