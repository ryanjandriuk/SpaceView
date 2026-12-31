#ifdef _WIN32
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#include "shader_library.h"
#include <algorithm>
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <regex>
#include <sstream>
#include <utility>

namespace fs = std::filesystem;

namespace
{

fs::path ExecutablePath()
{
#ifdef _WIN32
    std::wstring path(32768, L'\0');
    path.resize(GetModuleFileNameW(nullptr, path.data(), (DWORD)path.size()));
    return path;
#elif defined(__APPLE__)
    char path[4096];
    uint32_t size = sizeof(path);
    return _NSGetExecutablePath(path, &size) == 0 ? path : "";
#else
    std::error_code error;
    return fs::read_symlink("/proc/self/exe", error);
#endif
}

fs::path FindShaderDir()
{
    fs::path beside_exe = ExecutablePath().parent_path() / "shaders";
    std::error_code error;
    return fs::is_directory(beside_exe, error) ? beside_exe : fs::path(SPACEVIEW_SHADER_DIR);
}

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
        std::cerr << name << " failed to compile (0 is the .frag file, 1 to 4 are the files above, 5 is common.glsl, 6 is config.glsl):\n"
                  << log << '\n';
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

GLuint LinkProgram(const std::string& vertex_source, const std::string& fragment_source, const std::string& name)
{
    GLuint vertex = CompileShader(GL_VERTEX_SHADER, vertex_source, "raymarch.vert");
    GLuint fragment = CompileShader(GL_FRAGMENT_SHADER, fragment_source, name);

    GLuint program = 0;
    if (vertex && fragment)
    {
        program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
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
    glDeleteShader(fragment);
    return program;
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

std::vector<std::string> ListShaders(const fs::path& folder)
{
    std::vector<std::string> names;
    std::error_code error;
    for (const auto& entry : fs::directory_iterator(folder, error))
        if (entry.path().extension() == ".glsl") names.push_back(entry.path().stem().string());
    std::sort(names.begin(), names.end());
    return names;
}

} // namespace

const fs::path SHADER_DIR = FindShaderDir();

bool ShaderLibrary::Load()
{
    std::vector<std::string> found[COMPONENT_COUNT];
    for (int i = 0; i < COMPONENT_COUNT; i++)
    {
        found[i] = ListShaders(SHADER_DIR / components[i].folder);
        if (found[i].empty()) return false;
    }

    auto old_programs = std::exchange(programs, {});
    auto old_tables = std::exchange(tables, {});
    for (int i = 0; i < COMPONENT_COUNT; i++)
    {
        Component& component = components[i];
        component.names = found[i];
        auto it = std::find(component.names.begin(), component.names.end(), component.selected);
        component.index = it == component.names.end() ? 0 : it - component.names.begin();
        component.selected = component.names[component.index];
    }

    if (!CurrentProgram())
    {
        Selection selection = CurrentSelection();
        if (old_programs.contains(selection))
        {
            std::swap(programs[selection], old_programs[selection]);
            std::swap(tables, old_tables);
        }
        else
        {
            for (int i = 0; i < COMPONENT_COUNT; i++)
                if (!CurrentProgram()) Select(i, 1);
        }
    }
    for (const auto& [selection, program] : old_programs) glDeleteProgram(program);
    for (const auto& [space, textures] : old_tables) glDeleteTextures(TABLE_COUNT, textures.data());
    return CurrentProgram() != 0;
}

void ShaderLibrary::Select(int selected_component, int step)
{
    Component& component = components[selected_component];
    size_t count = component.names.size();
    for (size_t i = 0; i < count; i++)
    {
        component.index = (component.index + count + step) % count;
        if (CurrentProgram()) break;
    }
    component.selected = component.names[component.index];
}

Selection ShaderLibrary::CurrentSelection() const
{
    Selection selection;
    for (int i = 0; i < COMPONENT_COUNT; i++) selection[i] = components[i].names[components[i].index];
    return selection;
}

GLuint ShaderLibrary::CurrentProgram()
{
    Selection selection = CurrentSelection();
    auto it = programs.find(selection);
    if (it == programs.end()) it = programs.emplace(selection, BuildProgram(selection)).first;
    if (tables.contains(selection[SPACE])) BindTables(tables[selection[SPACE]]);
    return it->second;
}

GLuint ShaderLibrary::BuildProgram(const Selection& selection)
{
    auto vertex_source = ReadFile(SHADER_DIR / "raymarch.vert");
    auto config = ReadFile(SHADER_DIR / "config.glsl");
    auto common = ReadFile(SHADER_DIR / "common.glsl");
    auto raymarcher = ReadFile(SHADER_DIR / "raymarch.frag");
    if (!vertex_source || !config || !common || !raymarcher) return 0;

    std::string name, files;
    for (int i = 0; i < COMPONENT_COUNT; i++)
    {
        std::string file = components[i].folder + "/" + selection[i] + ".glsl";
        auto source = ReadFile(SHADER_DIR / file);
        if (!source) return 0;

        name += (i ? " + " : "") + file;
        if (i == SCENE) files += std::format("#line 1 {}\n{}\n", COMPONENT_COUNT + 1, *common);
        files += std::format("#line 1 {}\n{}\n", i + 1, *source);
    }
    files += "#line 1 0\n" + *raymarcher;

    std::string fragment = "#version 330 core\n";
    if (!std::regex_search(StripComments(files), std::regex(R"(\bfloat\s+metric\s*\()"))) fragment += "#define METRIC_IS_NORM\n";
    fragment += std::format("#line 1 {}\n{}\n", COMPONENT_COUNT + 2, *config) + files;

    GLuint program = LinkProgram(*vertex_source, fragment, name);
    if (program && UsesTables(program))
    {
        SetTableUniforms(program);
        if (!LoadTables(selection[SPACE]))
        {
            glDeleteProgram(program);
            program = 0;
        }
    }
    return program;
}

bool ShaderLibrary::LoadTables(const std::string& space)
{
    if (tables.contains(space)) return true;

    std::string file = components[SPACE].folder + "/" + space + ".glsl";
    auto vertex_source = ReadFile(SHADER_DIR / "raymarch.vert");
    auto source = ReadFile(SHADER_DIR / file);
    auto main = ReadFile(SHADER_DIR / "table.frag");
    if (!vertex_source || !source || !main) return false;

    GLuint program = LinkProgram(*vertex_source, std::format("#version 330 core\n#line 1 1\n{}\n#line 1 0\n{}", *source, *main), "table.frag + " + file);
    if (!program) return false;
    tables[space] = CreateTables(program);
    glDeleteProgram(program);
    return true;
}
