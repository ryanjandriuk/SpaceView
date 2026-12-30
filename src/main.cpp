#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

const fs::path SHADER_DIR = SPACEVIEW_SHADER_DIR;
const float MIN_P = 0.25f;
const float MAX_P = 32.f;
const float MOUSE_SENSITIVITY = 0.002f; // radians per pixel
const float MAX_PITCH = 1.55f; // just short of straight up

struct Space
{
    std::string name;
    GLuint program;
};

struct App
{
    std::vector<Space> spaces;
    size_t current = 0;
    bool vsync = true;
};

// +x is forward, +y is right and +z is up when yaw and pitch are 0.
struct Camera
{
    float pos[3] = { 0, 0, 0 };
    float yaw = 0;
    float pitch = 0;
    float focal_length = 1;
    float axes[3][3]; // forward, right, up

    Camera() { Turn(0, 0); }

    void Turn(float yaw_delta, float pitch_delta)
    {
        yaw += yaw_delta;
        pitch = std::clamp(pitch + pitch_delta, -MAX_PITCH, MAX_PITCH);

        float cy = std::cos(yaw), sy = std::sin(yaw);
        float cp = std::cos(pitch), sp = std::sin(pitch);
        float turned[3][3] = { { cp * cy, cp * sy, sp }, { -sy, cy, 0 }, { -sp * cy, -sp * sy, cp } };
        std::copy(&turned[0][0], &turned[0][0] + 9, &axes[0][0]);
    }

    void Move(float forward, float right, float up)
    {
        for (int i = 0; i < 3; i++) pos[i] += forward * axes[0][i] + right * axes[1][i];
        pos[2] += up;
    }
};

std::string ReadFile(const fs::path& path)
{
    std::ifstream file(path);
    std::stringstream text;
    text << file.rdbuf();
    return text.str();
}

GLuint CompileShader(GLenum type, const std::string& source, const std::string& name)
{
    GLuint shader = glCreateShader(type);
    const char* text = source.c_str();
    glShaderSource(shader, 1, &text, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[4096];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << name << " failed to compile (source 1 is the space file, 0 is raymarch.frag):\n" << log << '\n';
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

GLuint BuildProgram(const fs::path& space_path)
{
    std::string name = space_path.filename().string();
    std::string space = ReadFile(space_path);
    bool is_metric = std::regex_search(space, std::regex(R"(\bfloat\s+metric\s*\()"));

    std::string fragment = "#version 330 core\n";
    if (!is_metric) fragment += "#define SPACE_IS_NORM\n";
    fragment += "#line 1 1\n" + space + "\n#line 1 0\n" + ReadFile(SHADER_DIR / "raymarch.frag");

    GLuint vertex = CompileShader(GL_VERTEX_SHADER, ReadFile(SHADER_DIR / "raymarch.vert"), "raymarch.vert");
    GLuint fragment_shader = CompileShader(GL_FRAGMENT_SHADER, fragment, name);

    GLuint program = 0;
    if (vertex && fragment_shader)
    {
        program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment_shader);
        glLinkProgram(program);

        GLint ok;
        glGetProgramiv(program, GL_LINK_STATUS, &ok);
        if (!ok)
        {
            char log[4096];
            glGetProgramInfoLog(program, sizeof(log), nullptr, log);
            std::cerr << name << " failed to link:\n" << log << '\n';
            glDeleteProgram(program);
            program = 0;
        }
    }
    glDeleteShader(vertex);
    glDeleteShader(fragment_shader);
    return program;
}

// Loads every file in shaders/spaces/. A space that fails to compile keeps its last working version.
void LoadSpaces(App& app)
{
    std::string selected = app.spaces.empty() ? "euclidean" : app.spaces[app.current].name;

    std::vector<fs::path> paths;
    std::error_code error;
    for (const auto& entry : fs::directory_iterator(SHADER_DIR / "spaces", error))
        if (entry.path().extension() == ".glsl") paths.push_back(entry.path());
    std::sort(paths.begin(), paths.end());

    std::vector<Space> loaded;
    for (const auto& path : paths)
    {
        std::string name = path.stem().string();
        GLuint program = BuildProgram(path);
        auto old = std::find_if(app.spaces.begin(), app.spaces.end(), [&](const Space& s) { return s.name == name; });
        if (!program && old != app.spaces.end()) std::swap(program, old->program);
        if (program) loaded.push_back({ name, program });
    }
    if (loaded.empty()) return;

    for (const Space& space : app.spaces) glDeleteProgram(space.program);
    app.spaces = loaded;
    app.current = 0;
    for (size_t i = 0; i < loaded.size(); i++)
        if (loaded[i].name == selected) app.current = i;
}

void Render(GLuint program, const Camera& camera, float p, int width, int height)
{
    glViewport(0, 0, width, height);
    glUseProgram(program);
    glUniform2f(glGetUniformLocation(program, "u_resolution"), (float)width, (float)height);
    glUniform3fv(glGetUniformLocation(program, "u_cam_pos"), 1, camera.pos);
    glUniformMatrix3fv(glGetUniformLocation(program, "u_camera"), 1, GL_FALSE, &camera.axes[0][0]);
    glUniform1f(glGetUniformLocation(program, "u_focal_length"), camera.focal_length);
    glUniform1f(glGetUniformLocation(program, "u_p"), p); // ignored by spaces that don't declare it
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void OnKey(GLFWwindow* window, int key, int, int action, int)
{
    if (action != GLFW_PRESS) return;

    App& app = *static_cast<App*>(glfwGetWindowUserPointer(window));
    size_t count = app.spaces.size();
    if (key == GLFW_KEY_RIGHT) app.current = (app.current + 1) % count;
    if (key == GLFW_KEY_LEFT) app.current = (app.current + count - 1) % count;
    if (key == GLFW_KEY_R) LoadSpaces(app);
    if (key == GLFW_KEY_V) glfwSwapInterval(app.vsync = !app.vsync);
    if (key == GLFW_KEY_ESCAPE) glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void OnMouseButton(GLFWwindow* window, int, int action, int)
{
    if (action == GLFW_PRESS) glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(640, 480, "SpaceView", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Could not create window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to load OpenGL\n";
        glfwTerminate();
        return 1;
    }

    App app;
    LoadSpaces(app);
    if (app.spaces.empty())
    {
        std::cerr << "No usable spaces in " << SHADER_DIR / "spaces" << '\n';
        glfwTerminate();
        return 1;
    }
    glfwSetWindowUserPointer(window, &app);
    glfwSetKeyCallback(window, OnKey);
    glfwSetMouseButtonCallback(window, OnMouseButton);
    if (glfwRawMouseMotionSupported()) glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    glfwSwapInterval(app.vsync);

    // Core profile requires a bound vertex array even though the shader reads no vertex data.
    GLuint vertex_array;
    glGenVertexArrays(1, &vertex_array);
    glBindVertexArray(vertex_array);

    Camera camera;
    float p = 2.f;

    bool was_looking = false;
    double last_mouse_x = 0, last_mouse_y = 0;

    double last_frame = glfwGetTime();
    double last_title = last_frame;
    int frames = 0;
    while (!glfwWindowShouldClose(window))
    {
        double now = glfwGetTime();
        float delta_time = (float)(now - last_frame);
        last_frame = now;

        auto axis = [&](int positive, int negative) {
            return (glfwGetKey(window, positive) - glfwGetKey(window, negative)) * delta_time;
        };
        camera.Move(axis(GLFW_KEY_W, GLFW_KEY_S), axis(GLFW_KEY_D, GLFW_KEY_A), axis(GLFW_KEY_SPACE, GLFW_KEY_LEFT_CONTROL));
        camera.focal_length += axis(GLFW_KEY_UP, GLFW_KEY_DOWN);
        p = std::clamp(p * std::exp(axis(GLFW_KEY_E, GLFW_KEY_Q)), MIN_P, MAX_P);

        // Skip the first frame after a click, when the cursor position jumps.
        bool looking = glfwGetInputMode(window, GLFW_CURSOR) == GLFW_CURSOR_DISABLED;
        double mouse_x, mouse_y;
        glfwGetCursorPos(window, &mouse_x, &mouse_y);
        if (looking && was_looking)
            camera.Turn((float)(mouse_x - last_mouse_x) * MOUSE_SENSITIVITY, (float)(last_mouse_y - mouse_y) * MOUSE_SENSITIVITY);
        was_looking = looking;
        last_mouse_x = mouse_x;
        last_mouse_y = mouse_y;

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        const Space& space = app.spaces[app.current];
        Render(space.program, camera, p, width, height);

        frames++;
        if (now - last_title >= 0.1)
        {
            int fps = (int)(frames / (now - last_title) + 0.5);
            bool uses_p = glGetUniformLocation(space.program, "u_p") != -1;
            std::string label = uses_p ? std::format("{} (p = {:.2f})", space.name, p) : space.name;
            glfwSetWindowTitle(window, std::format("SpaceView - {} - {} FPS", label, fps).c_str());
            last_title = now;
            frames = 0;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
}
