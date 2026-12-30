#pragma once

#include "camera.h"
#include "config.h"
#include "renderer.h"
#include "shader_library.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class App
{
public:
    App() = default;
    App(const App&) = delete;
    App& operator=(const App&) = delete;
    ~App();

    bool Start();
    void Run();

private:
    static void OnKey(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void OnMouseButton(GLFWwindow* window, int button, int action, int mods);

    void HandleKeys(GLuint program, float delta_time);
    void HandleMouse();
    void UpdateTitle(GLuint program, int fps);

    GLFWwindow* window = nullptr;
    ShaderLibrary shaders;
    Camera camera;
    Parameters parameters;
    GLuint move_framebuffer = 0;
    bool vsync = START_VSYNC;

    bool was_looking = false;
    double last_mouse_x = 0;
    double last_mouse_y = 0;
};
