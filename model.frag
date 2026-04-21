#version 430 core

out vec4 FragColor;
in vec3 fcolor;

void main(void)
{
    FragColor = vec4(fcolor, 1.0);
}
