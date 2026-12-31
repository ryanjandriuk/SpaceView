#include "tables.h"

namespace
{

struct TableInfo
{
    const char* name;
    GLint format;
    int size;
};

constexpr TableInfo TABLES[TABLE_COUNT] = {
    { "u_distance_table", GL_R32F, 256 },
    { "u_start_table", GL_RGBA32F, 128 },
};

} // namespace

bool UsesTables(GLuint program)
{
    for (const TableInfo& table : TABLES)
        if (glGetUniformLocation(program, table.name) != -1) return true;
    return false;
}

Tables CreateTables(GLuint table_program)
{
    Tables tables;
    glGenTextures(TABLE_COUNT, tables.data());
    GLuint framebuffer;
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glUseProgram(table_program);
    glUniform1f(glGetUniformLocation(table_program, "u_radius"), 1.0f);

    for (int i = 0; i < TABLE_COUNT; i++)
    {
        int size = TABLES[i].size;
        glBindTexture(GL_TEXTURE_3D, tables[i]);
        glTexImage3D(GL_TEXTURE_3D, 0, TABLES[i].format, size, size, size, 0, GL_RGBA, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

        glViewport(0, 0, size, size);
        glUniform1i(glGetUniformLocation(table_program, "u_table"), i);
        glUniform1i(glGetUniformLocation(table_program, "u_size"), size);
        for (int layer = 0; layer < size; layer++)
        {
            glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, tables[i], 0, layer);
            glUniform1i(glGetUniformLocation(table_program, "u_layer"), layer);
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteFramebuffers(1, &framebuffer);
    return tables;
}

void BindTables(const Tables& tables)
{
    for (int i = 0; i < TABLE_COUNT; i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_3D, tables[i]);
    }
    glActiveTexture(GL_TEXTURE0);
}

void SetTableUniforms(GLuint program)
{
    glUseProgram(program);
    for (int i = 0; i < TABLE_COUNT; i++) glUniform1i(glGetUniformLocation(program, TABLES[i].name), i);
}
