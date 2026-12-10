#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <math.h>
#include "shader/shader.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void processInput(GLFWwindow *window);

const char *fragmentShaderSourceVerde = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(0.2f, 1.0f, 0.5f, 1.0f);\n"
    "}\0";

//settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main(void)
{

    //preparando o GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if(window == NULL){
        printf("Flailed to create GLFW window");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    //Inicializando o GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        printf("Failed to initialize GLAD");
        return -1;
    }

    //Vertex Shader
    //unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    //glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    //glCompileShader(vertexShader);

    //int sucesso;
    //char infoLog[512];

    //glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &sucesso);
    //if(!sucesso){
    //    glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
    //    printf("ERROR::SHADER::VERTEX::COMPILATION_FAILED\n%s", infoLog);
    //}

    //Fragment Shader
    //unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    //glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    //glCompileShader(fragmentShader);

    //glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &sucesso);
    //if(!sucesso){
    //    glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
    //    printf("ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n%s", infoLog);
    //}

    //unsigned int fragmenteShaderVerde = glCreateShader(GL_FRAGMENT_SHADER);
    //glShaderSource(fragmenteShaderVerde, 1, &fragmentShaderSourceVerde, NULL);
    //glCompileShader(fragmenteShaderVerde);

    //Program Shader
    //unsigned int shaderProgram = glCreateProgram();
    //glAttachShader(shaderProgram, vertexShader);
    //glAttachShader(shaderProgram, fragmentShader);
    //glLinkProgram(shaderProgram);

    //glGetProgramiv(shaderProgram, GL_LINK_STATUS, &sucesso);
    //if(!sucesso){
    //    glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
    //    printf("ERROR::SHADER::PROGRAM::COMPILATION_FAILED\n%s", infoLog);
    //}

    //unsigned int shaderProgramVerde = glCreateProgram();
    //glAttachShader(shaderProgramVerde, vertexShader);
    //glAttachShader(shaderProgramVerde, fragmenteShaderVerde);
    //glLinkProgram(shaderProgramVerde);

    //glDeleteShader(vertexShader);
    //glDeleteShader(fragmentShader);
    //glDeleteShader(fragmenteShaderVerde);

    Shader ourShader = shader_create("shaders/shader.vert", "shaders/shader.frag");
    if (ourShader.ID == 0)
    {
        glfwTerminate();
        return -1;
    }
    

    //Buffers
    float triangulo1[] = {
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // bottom left
        0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom right
        0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f // top
    };

    float triangulo2[] = {
        0.0f, 0.0f, 0.0f, 
        -0.5f, 0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f
    };

    //unsigned int indices[] = {
    //    0, 1, 3,
    //    1, 2, 3
    //};

    unsigned int VBOs[2], VAOs[2];
    //unsigned int VBO, VAO, EBO;
    glGenBuffers(2, VBOs);
    glGenVertexArrays(2, VAOs);
    //glGenBuffers(1, &EBO);

    glBindVertexArray(VAOs[0]);
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangulo1), triangulo1, GL_STATIC_DRAW);
    // position attribute
    glVertexAttribPointer(0,3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(VAOs[1]);
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangulo2), triangulo2, GL_STATIC_DRAW);
    glVertexAttribPointer(0,3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    int nrAttributes;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
    printf("Maximum nr of vertex attributes supported: %d", nrAttributes);


    while (!glfwWindowShouldClose(window))
    {
        //input
        processInput(window);
        
        //rendering
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        //glUseProgram(shaderProgram);

        shader_use(&ourShader);

        //float timeValue = glfwGetTime();
        //float yellowValue = (sin(timeValue) / 2.0f) + 0.5f;
        //int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
        //glUniform4f(vertexColorLocation, yellowValue, yellowValue, 0.0f, 1.0f);

        shader_set_float(&ourShader, "someUniForm", 1.0f);

        glBindVertexArray(VAOs[0]);
        //glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        
        //glUseProgram(shaderProgramVerde);
        //glBindVertexArray(VAOs[1]);
        //glDrawArrays(GL_TRIANGLES, 0, 3);

        //check and call events and swap the buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}