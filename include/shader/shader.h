#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <stdbool.h>

typedef struct
{
    unsigned int ID;
} Shader;

Shader shader_create(const char* vertexPath, const char* fragmentPhath);
void shader_use(const Shader* shader);
void shader_delete(Shader* shader);

void shader_set_bool(const Shader* shader, const char* name, bool value);
void shader_set_int(const Shader* shader, const char* name, int value);
void shader_set_float(const Shader* shader, const char* name, float value);
void shader_set_vec4(const Shader* shader, const char* name, float x, float y, float z, float w);
void shader_set_vec3(const Shader* shader, const char* name, float x, float y, float z);
void shader_set_vec2(const Shader* shader, const char* name, float x, float y);

#endif

