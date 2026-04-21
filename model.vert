#version 430 core

in vec3 vertex;
in vec3 color;
out vec3 fcolor;

uniform mat4 TG;
uniform mat4 Proj;
uniform mat4 View;

void main(void)
{
    fcolor = color;
    gl_Position = Proj * View * TG * vec4(vertex, 1.0);
}
