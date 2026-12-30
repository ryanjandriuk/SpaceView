#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <regex>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

const fs::path SHADER_DIR = SPACEVIEW_SHADER_DIR;
const float MIN_P = 0.25f;
const float MAX_P = 32.f;
const float MIN_RADIUS = 1.f;
const float MAX_RADIUS = 64.f;
const float MOUSE_SENSITIVITY = 0.002f;
const float MAX_PITCH = 1.55f;
const float MIN_FOCAL_LENGTH = 0.1f;
const float MAX_DELTA_TIME = 0.1f;

struct SpaceComponent
{
    std::string folder;
    std::string selected;
    std::vector<std::string> names;
    size_t index = 0;
};

// Order matters: later files can use functions from earlier ones.
enum { VECTOR_SPACE, METRIC, RAYS, SCENE, COMPONENT_COUNT };
using Space = std::array<std::string, COMPONENT_COUNT>;

struct App
{
    SpaceComponent components[COMPONENT_COUNT] = {
        { "vector_spaces", "standard" },
        { "metrics", "euclidean" },
        { "rays", "straight" },
        { "scenes", "spheres" },
    };
    std::map<Space, GLuint> programs;
    bool vsync = true;
};

struct Parameters
{
    float p = 2;
    float radius = 4;
};

struct Camera
{
    float pos[3] = { 0, 0, 0 };
    float yaw = 0;
    float pitch = 0;
    float focal_length = 1;
    float axes[3][3];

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
};

std::optional<std::string> ReadFile(const fs::path& path)
{
    std::ifstream file(path);
    if (!file)
    {
        std::cerr << "Could not open " << path << '\n';
        return std::nullopt;
    }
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
        std::cerr << name << " failed to compile (source 0 is raymarch.frag, 1 to 4 are the files named above, 5 is common.glsl):\n"
                  << log << '\n';
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

std::string StripComments(const std::string& source)
{
    std::string code;
    size_t i = 0;
    while (i < source.size())
    {
        bool line = source.compare(i, 2, "//") == 0;
        bool block = source.compare(i, 2, "/*") == 0;
        if (!line && !block)
        {
            code += source[i++];
            continue;
        }
        size_t end = source.find(line ? "\n" : "*/", i + 2);
        if (end == std::string::npos) break;
        i = line ? end : end + 2;
        code += ' ';
    }
    return code;
}

GLuint BuildProgram(const App& app, const Space& space)
{
    auto vertex_source = ReadFile(SHADER_DIR / "raymarch.vert");
    auto common = ReadFile(SHADER_DIR / "common.glsl");
    auto raymarcher = ReadFile(SHADER_DIR / "raymarch.frag");
    if (!vertex_source || !common || !raymarcher) return 0;

    std::string name, files;
    for (int i = 0; i < COMPONENT_COUNT; i++)
    {
        std::string file = app.components[i].folder + "/" + space[i] + ".glsl";
        auto source = ReadFile(SHADER_DIR / file);
        if (!source) return 0;

        name += (i ? " + " : "") + file;
        if (i == SCENE) files += std::format("#line 1 {}\n{}\n", COMPONENT_COUNT + 1, *common);
        files += std::format("#line 1 {}\n{}\n", i + 1, *source);
    }
    files += "#line 1 0\n" + *raymarcher;

    std::string fragment = "#version 330 core\n";
    if (!std::regex_search(StripComments(files), std::regex(R"(\bfloat\s+metric\s*\()"))) fragment += "#define METRIC_IS_NORM\n";
    fragment += files;

    GLuint vertex = CompileShader(GL_VERTEX_SHADER, *vertex_source, "raymarch.vert");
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

std::vector<std::string> ListShaders(const fs::path& folder)
{
    std::vector<std::string> names;
    std::error_code error;
    for (const auto& entry : fs::directory_iterator(folder, error))
        if (entry.path().extension() == ".glsl") names.push_back(entry.path().stem().string());
    std::sort(names.begin(), names.end());
    return names;
}

Space SelectedSpace(const App& app)
{
    Space space;
    for (int i = 0; i < COMPONENT_COUNT; i++) space[i] = app.components[i].names[app.components[i].index];
    return space;
}

GLuint CurrentProgram(App& app)
{
    Space space = SelectedSpace(app);
    auto it = app.programs.find(space);
    if (it == app.programs.end()) it = app.programs.emplace(space, BuildProgram(app, space)).first;
    return it->second;
}

void Select(App& app, SpaceComponent& component, int step)
{
    size_t count = component.names.size();
    for (size_t i = 0; i < count; i++)
    {
        component.index = (component.index + count + step) % count;
        if (CurrentProgram(app)) break;
    }
    component.selected = component.names[component.index];
}

bool LoadShaders(App& app)
{
    std::vector<std::string> found[COMPONENT_COUNT];
    for (int i = 0; i < COMPONENT_COUNT; i++)
    {
        found[i] = ListShaders(SHADER_DIR / app.components[i].folder);
        if (found[i].empty()) return false;
    }

    auto old_programs = std::exchange(app.programs, {});
    for (int i = 0; i < COMPONENT_COUNT; i++)
    {
        SpaceComponent& component = app.components[i];
        component.names = found[i];
        auto it = std::find(component.names.begin(), component.names.end(), component.selected);
        component.index = it == component.names.end() ? 0 : it - component.names.begin();
        component.selected = component.names[component.index];
    }

    if (!CurrentProgram(app))
    {
        Space space = SelectedSpace(app);
        if (old_programs.contains(space))
        {
            std::swap(app.programs[space], old_programs[space]);
        }
        else
        {
            for (SpaceComponent& component : app.components)
                if (!CurrentProgram(app)) Select(app, component, 1);
        }
    }
    for (const auto& [space, program] : old_programs) glDeleteProgram(program);
    return CurrentProgram(app) != 0;
}

void SetParameters(GLuint program, const Parameters& parameters)
{
    glUseProgram(program);
    glUniform1f(glGetUniformLocation(program, "u_p"), parameters.p);
    glUniform1f(glGetUniformLocation(program, "u_radius"), parameters.radius);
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
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, 1, 1, 0, GL_RGBA, GL_FLOAT, nullptr);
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
    for (int i = 0; i < 3; i++) step[i] = forward * camera.axes[0][i] + right * camera.axes[1][i];
    step[2] += up;

    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glViewport(0, 0, 1, 1);
    glUseProgram(program);
    glUniform1i(glGetUniformLocation(program, "u_moving"), GL_TRUE);
    glUniform3fv(glGetUniformLocation(program, "u_cam_pos"), 1, camera.pos);
    glUniform3fv(glGetUniformLocation(program, "u_step"), 1, step);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glReadPixels(0, 0, 1, 1, GL_RGB, GL_FLOAT, camera.pos);
    glUniform1i(glGetUniformLocation(program, "u_moving"), GL_FALSE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void OnKey(GLFWwindow* window, int key, int, int action, int)
{
    if (action != GLFW_PRESS) return;

    App& app = *static_cast<App*>(glfwGetWindowUserPointer(window));
    if (key == GLFW_KEY_RIGHT) Select(app, app.components[METRIC], 1);
    if (key == GLFW_KEY_LEFT) Select(app, app.components[METRIC], -1);
    if (key == GLFW_KEY_TAB) Select(app, app.components[VECTOR_SPACE], 1);
    if (key == GLFW_KEY_F) Select(app, app.components[RAYS], 1);
    if (key == GLFW_KEY_C) Select(app, app.components[SCENE], 1);
    if (key == GLFW_KEY_R) LoadShaders(app);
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
    if (!LoadShaders(app))
    {
        std::cerr << "No usable shaders in " << SHADER_DIR << '\n';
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

    GLuint move_framebuffer = CreateMoveFramebuffer();

    Camera camera;
    Parameters parameters;

    bool was_looking = false;
    double last_mouse_x = 0, last_mouse_y = 0;

    double last_frame = glfwGetTime();
    double last_title = last_frame;
    int frames = 0;
    while (!glfwWindowShouldClose(window))
    {
        double now = glfwGetTime();
        float delta_time = std::min((float)(now - last_frame), MAX_DELTA_TIME);
        last_frame = now;

        auto axis = [&](int positive, int negative) { return (glfwGetKey(window, positive) - glfwGetKey(window, negative)) * delta_time; };
        parameters.p = std::clamp(parameters.p * std::exp(axis(GLFW_KEY_E, GLFW_KEY_Q)), MIN_P, MAX_P);
        parameters.radius = std::clamp(parameters.radius * std::exp(axis(GLFW_KEY_X, GLFW_KEY_Z)), MIN_RADIUS, MAX_RADIUS);

        GLuint program = CurrentProgram(app);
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
        Render(program, camera, width, height);

        frames++;
        if (now - last_title >= 0.1)
        {
            int fps = (int)(frames / (now - last_title) + 0.5);
            Space space = SelectedSpace(app);
            std::string label = space[SCENE] + ", " + space[METRIC];
            if (glGetUniformLocation(program, "u_p") != -1) label += std::format(" (p = {:.2f})", parameters.p);
            label += " in " + space[VECTOR_SPACE];
            if (glGetUniformLocation(program, "u_radius") != -1) label += std::format(" (radius = {:.2f})", parameters.radius);
            label += ", " + space[RAYS] + " rays";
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
