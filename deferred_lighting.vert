#version 430 core

in vec2 vertex;

out vec2 ftexCoord;

void main(void)
{
    // Convert from NDC [-1,1] to UV [0,1]
    ftexCoord   = vertex * 0.5 + 0.5;
    gl_Position = vec4(vertex, 0.0, 1.0);
}
