#version 430 core
in vec3 vertex;
in vec3 color;
//out vec3 fcolor;
//uniform float scalefactor;


//uniform vec2 size;


void main(void)
{
    //fcolor=color;
    gl_Position = vec4(vertex, 1.0);
}
