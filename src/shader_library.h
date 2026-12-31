#pragma once

#include "tables.h"
#include <glad/glad.h>
#include <array>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

inline const std::filesystem::path SHADER_DIR = SPACEVIEW_SHADER_DIR;

// Order matters: later files can use functions from earlier ones.
enum { SPACE, METRIC, RAYS, SCENE, COMPONENT_COUNT };
using Selection = std::array<std::string, COMPONENT_COUNT>;

class ShaderLibrary
{
public:
    bool Load();
    void Select(int component, int step);
    Selection CurrentSelection() const;
    GLuint CurrentProgram();

private:
    struct Component
    {
        std::string folder;
        std::string selected;
        std::vector<std::string> names;
        size_t index = 0;
    };

    GLuint BuildProgram(const Selection& selection);
    bool LoadTables(const std::string& space);

    Component components[COMPONENT_COUNT] = {
        { "spaces", "standard" },
        { "metrics", "euclidean" },
        { "rays", "geodesic" },
        { "scenes", "spheres" },
    };
    std::map<Selection, GLuint> programs;
    std::map<std::string, Tables> tables; // by space
};
