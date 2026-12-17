#include "shader/shader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char* read_file(const char* path){
    FILE* f = fopen(path, "rb");
    if(!f){
        fprintf(stderr, "ERRO: nao foi possivel abrir o arquivo: %s\n", path);
        return NULL;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    char* buffer = malloc(size + 1);
    if(!buffer){
        fclose(f);
        return NULL;
    }

    size_t read = fread(buffer, 1, size, f);

    buffer[read] = '\0';

    fclose(f);
    return buffer;
}

static bool check_errors(unsigned int object, const char* type){
    int success;
    char infoLog[1024];

    if(strcmp(type, "PROGRAM") != 0){
        glGetShaderiv(object, GL_COMPILE_STATUS, &success);

        if(!success){
            glGetShaderInfoLog(object, 1024, NULL, infoLog);
            fprintf(stderr, "ERRO de compilacao do shader (%s): \n%s\n", type, infoLog);
            return false;
        }
    }else{
        glGetProgramiv(object, GL_LINK_STATUS, &success);
        
        if(!success){
            glGetProgramInfoLog(object, 1024, NULL, infoLog);
            fprintf(stderr, "ERRO de linkagem do programa:\n%s\n", infoLog);
            return false;
        }
    }
    return true;
}

Shader shader_create(const char* vertexPath, const char* fragmentPath){
    Shader shader = { 0 };

    char* vCode = read_file(vertexPath);
    char* fCode = read_file(fragmentPath);

    if(!vCode || !fCode){
        free(vCode);
        free(fCode);
        return shader;
    }

    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, (const char**)&vCode, NULL);
    glCompileShader(vertex);
    bool ok = check_errors(vertex, "VERTEX");

    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, (const char**)&fCode, NULL);
    glCompileShader(fragment);
    ok = check_errors(fragment, "FRAGMENT") && ok;

    free(vCode);
    free(fCode);

    if(ok) {
        shader.ID = glCreateProgram();
        glAttachShader(shader.ID, vertex);
        glAttachShader(shader.ID, fragment);
        glLinkProgram(shader.ID);

        if (!check_errors(shader.ID, "PROGRAM")){
            glDeleteProgram(shader.ID);
            shader.ID = 0;
        }
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return shader;
}

void shader_use(const Shader* shader){
    glUseProgram(shader->ID);
}

void shader_delete(Shader* shader){
    glDeleteProgram(shader->ID);
    shader->ID = 0;
}

void shader_set_bool(const Shader* shader, const char* name, bool value){
    glUniform1i(glGetUniformLocation(shader->ID, name), (int)value);
}

void shader_set_int(const Shader* shader, const char* name, int value){
    glUniform1i(glGetUniformLocation(shader->ID, name), value);
}

void shader_set_float(const Shader* shader, const char* name, float value){
    glUniform1f(glGetUniformLocation(shader->ID, name), value);
}

void shader_set_vec4(const Shader* shader, const char* name, float x, float y, float z, float w){
    glUniform4f(glGetUniformLocation(shader->ID, name), x, y, z, w);
}

void shader_set_vec3(const Shader* shader, const char* name, float x, float y, float z){
    glUniform3f(glGetUniformLocation(shader->ID, name), x, y, z);
}

void shader_set_vec2(const Shader* shader, const char* name, float x, float y){
    glUniform2f(glGetUniformLocation(shader->ID, name), x, y);
}