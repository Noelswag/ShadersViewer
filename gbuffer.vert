#version 430 core

in vec3 vertex;
in vec3 normal;
in vec3 tangent;
in vec3 bitangent;
in vec3 color;       // matdiff
in vec3 matamb;
in vec3 matspec;
in float matshin;
in vec2 texCoord;

uniform mat4 TG;
uniform mat4 Proj;
uniform mat4 View;

out vec2 ftexCoord;

out vec3 matambFS;
out vec3 matdifFS;
out vec3 matspecFS;
out float matshinFS;

out vec3 normalSCO;
out vec4 vertexSCO;

out vec3 tangentSCO;
out vec3 bitangentSCO;

void main(void)
{
    ftexCoord    = texCoord;
    matambFS     = matamb;
    matdifFS     = color;
    matspecFS    = matspec;
    matshinFS    = matshin;

    mat3 normalMatrix = inverse(transpose(mat3(View * TG)));

    normalSCO    = normalMatrix * normal;
    tangentSCO   = normalMatrix * tangent;
    bitangentSCO = normalMatrix * bitangent;

    vertexSCO = View * TG * vec4(vertex, 1.0);

    gl_Position = Proj * View * TG * vec4(vertex, 1.0);
}
