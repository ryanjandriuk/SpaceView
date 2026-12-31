#include "app.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <string>

App::~App()
{
    if (window) glfwDestroyWindow(window);
    glfwTerminate();
}

bool App::Start()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "SpaceView", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Could not create window\n";
        return false;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to load OpenGL\n";
        return false;
    }

    GLuint vertex_array;
    glGenVertexArrays(1, &vertex_array);
    glBindVertexArray(vertex_array);

    if (!shaders.Load())
    {
        std::cerr << "No usable shaders in " << SHADER_DIR << '\n';
        return false;
    }
    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, OnKey);
    glfwSetMouseButtonCallback(window, OnMouseButton);
    if (glfwRawMouseMotionSupported()) glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    glfwSwapInterval(vsync);

    move_framebuffer = CreateMoveFramebuffer();
    return true;
}

void App::Run()
{
    double last_frame = glfwGetTime();
    double last_title = last_frame;
    int frames = 0;
    while (!glfwWindowShouldClose(window))
    {
        double now = glfwGetTime();
        float delta_time = std::min((float)(now - last_frame), MAX_DELTA_TIME);
        last_frame = now;

        GLuint program = shaders.CurrentProgram();
        HandleKeys(program, delta_time);
        HandleMouse();

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        Render(program, camera, width, height);

        frames++;
        if (now - last_title >= 0.1)
        {
            UpdateTitle(program, (int)(frames / (now - last_title) + 0.5));
            last_title = now;
            frames = 0;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void App::OnKey(GLFWwindow* window, int key, int, int action, int)
{
    if (action != GLFW_PRESS) return;

    App& app = *static_cast<App*>(glfwGetWindowUserPointer(window));
    if (key == GLFW_KEY_RIGHT) app.shaders.Select(METRIC, 1);
    if (key == GLFW_KEY_LEFT) app.shaders.Select(METRIC, -1);
    if (key == GLFW_KEY_TAB)
    {
        app.shaders.Select(SPACE, 1);
        app.camera.Level();
    }
    if (key == GLFW_KEY_F) app.shaders.Select(RAYS, 1);
    if (key == GLFW_KEY_C) app.shaders.Select(SCENE, 1);
    if (key == GLFW_KEY_R) app.shaders.Load();
    if (key == GLFW_KEY_V) glfwSwapInterval(app.vsync = !app.vsync);
    if (key == GLFW_KEY_ESCAPE) glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void App::OnMouseButton(GLFWwindow* window, int, int action, int)
{
    if (action == GLFW_PRESS) glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

void App::HandleKeys(GLuint program, float delta_time)
{
    auto axis = [&](int positive, int negative) { return (glfwGetKey(window, positive) - glfwGetKey(window, negative)) * delta_time; };
    parameters.p = std::clamp(parameters.p * std::exp(axis(GLFW_KEY_E, GLFW_KEY_Q)), MIN_P, MAX_P);
    parameters.radius = std::clamp(parameters.radius * std::exp(axis(GLFW_KEY_X, GLFW_KEY_Z)), MIN_RADIUS, MAX_RADIUS);
    parameters.fiber = std::clamp(parameters.fiber * std::exp(axis(GLFW_KEY_M, GLFW_KEY_N)), MIN_FIBER, MAX_FIBER);
    SetParameters(program, parameters);

    Move(
        program,
        move_framebuffer,
        camera,
        axis(GLFW_KEY_W, GLFW_KEY_S),
        axis(GLFW_KEY_D, GLFW_KEY_A),
        axis(GLFW_KEY_SPACE, GLFW_KEY_LEFT_CONTROL)
    );
    camera.focal_length = std::max(camera.focal_length + axis(GLFW_KEY_UP, GLFW_KEY_DOWN), MIN_FOCAL_LENGTH);
}

void App::HandleMouse()
{
    bool looking = glfwGetInputMode(window, GLFW_CURSOR) == GLFW_CURSOR_DISABLED;
    double mouse_x, mouse_y;
    glfwGetCursorPos(window, &mouse_x, &mouse_y);
    if (looking && was_looking)
        camera.Turn((float)(mouse_x - last_mouse_x) * MOUSE_SENSITIVITY, (float)(last_mouse_y - mouse_y) * MOUSE_SENSITIVITY);
    was_looking = looking;
    last_mouse_x = mouse_x;
    last_mouse_y = mouse_y;
}

void App::UpdateTitle(GLuint program, int fps)
{
    Selection selection = shaders.CurrentSelection();
    std::string label = selection[SCENE] + ", " + selection[METRIC];
    if (glGetUniformLocation(program, "u_p") != -1) label += std::format(" (p = {:.2f})", parameters.p);
    label += " in " + selection[SPACE];
    if (glGetUniformLocation(program, "u_radius") != -1) label += std::format(" (radius = {:.2f})", parameters.radius);
    if (glGetUniformLocation(program, "u_fiber") != -1) label += std::format(" (fiber = {:.2f})", parameters.fiber);
    label += ", " + selection[RAYS] + " rays";
    glfwSetWindowTitle(window, std::format("SpaceView - {} - {} FPS", label, fps).c_str());
}
