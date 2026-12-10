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

#endif

