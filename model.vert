#version 430 core

in vec3 vertex;
in vec3 color;
in vec2 texCoord;

out vec3 fcolor;
out vec2 ftexCoord;

uniform mat4 TG;
uniform mat4 Proj;
uniform mat4 View;

void main(void)
{
    fcolor = color;
    ftexCoord = texCoord;
    gl_Position = Proj * View * TG * vec4(vertex, 1.0);
}
