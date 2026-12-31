#pragma once

#include <glad/glad.h>
#include <array>

inline constexpr int TABLE_COUNT = 2;
using Tables = std::array<GLuint, TABLE_COUNT>;

bool UsesTables(GLuint program);
Tables CreateTables(GLuint table_program);
void BindTables(const Tables& tables);
void SetTableUniforms(GLuint program);
