#version 330 core
    
layout (location =0) in vec3 aPos;
layout (location =1) in vec3 aColor;
out vec3 ourColor;
out vec3 ourPosition;
uniform vec4 deslocamento;
void main(){

    vec3 posicao = aPos;

    if(gl_VertexID == 2){
        posicao.x += deslocamento.x;
    }

    if(gl_VertexID == 1){
        posicao.y += deslocamento.y;
    }

    if(gl_VertexID == 0){
        posicao.x += deslocamento.z;
    }

    gl_Position = vec4(aPos, 1.0);
    ourColor = aColor;
    ourPosition = aPos;
}