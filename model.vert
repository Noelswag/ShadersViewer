#version 430 core

in vec3 vertex;
in vec3 normal;
in vec3 color;       // matdiff (used when no texture)
in vec3 matamb;
in vec3 matspec;
in float matshin;
in vec2 texCoord;

uniform mat4 TG;
uniform mat4 Proj;
uniform mat4 View;

out vec3 fcolor;
out vec2 ftexCoord;

out vec3 matambFS;
out vec3 matdifFS;
out vec3 matspecFS;
out float matshinFS;

out vec3 normalSCO;   // normal in view (camera) space
out vec4 vertexSCO;  // vertex in view (camera) space

void main(void)
{
    fcolor      = color;
    ftexCoord   = texCoord;
    matambFS    = matamb;
    matdifFS    = color;    // diffuse == per-vertex colour
    matspecFS   = matspec;
    matshinFS   = matshin;

    // Normal matrix: inverse-transpose of the upper-left 3x3 of (View * TG)
    mat3 normalMatrix = inverse(transpose(mat3(View * TG)));
    normalSCO = normalMatrix * normal;

    vertexSCO = View * TG * vec4(vertex, 1.0);

    gl_Position = Proj * View * TG * vec4(vertex, 1.0);
}
