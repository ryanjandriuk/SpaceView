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
enum { VECTOR_SPACE, METRIC, RAYS, SCENE, COMPONENT_COUNT };
using Space = std::array<std::string, COMPONENT_COUNT>;

class ShaderLibrary
{
public:
    bool Load();
    void Select(int component, int step);
    Space SelectedSpace() const;
    GLuint CurrentProgram();

private:
    struct Component
    {
        std::string folder;
        std::string selected;
        std::vector<std::string> names;
        size_t index = 0;
    };

    GLuint BuildProgram(const Space& space);
    bool LoadTables(const std::string& vector_space);

    Component components[COMPONENT_COUNT] = {
        { "vector_spaces", "standard" },
        { "metrics", "euclidean" },
        { "rays", "geodesic" },
        { "scenes", "spheres" },
    };
    std::map<Space, GLuint> programs;
    std::map<std::string, Tables> tables; // by vector space
};
