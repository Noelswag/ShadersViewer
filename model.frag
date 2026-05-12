#version 430 core

out vec4 FragColor;
in vec3 fcolor;
in vec2 ftexCoord;

uniform sampler2D texMap;
uniform int hasTexture;

void main(void)
{
    if (hasTexture == 1) {
        FragColor = texture(texMap, ftexCoord);
    } else {
        FragColor = vec4(fcolor, 1.0);
    }
}
