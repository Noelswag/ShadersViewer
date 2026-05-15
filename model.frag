#version 430 core

out vec4 FragColor;

in vec3 fcolor;
in vec2 ftexCoord;

in vec3 matambFS;
in vec3 matdifFS;
in vec3 matspecFS;
in float matshinFS;

in vec3 normalSCO;
in vec4 vertexSCO;

uniform sampler2D texMap;
uniform int hasTexture;

uniform vec3 lightPos;
uniform mat4 View;

// Ambient light intensity
vec3 llumAmbient = vec3(0.2, 0.2, 0.2);
vec3 colFocus    = vec3(1.0, 1.0, 1.0);  // white point light

vec3 Lambert(vec3 NormSCO, vec3 L, vec3 difColor)
{
    vec3 colRes = llumAmbient * matambFS;
    if (dot(L, NormSCO) > 0.0)
        colRes += colFocus * difColor * dot(L, NormSCO);
    return colRes;
}

vec3 Phong(vec3 NormSCO, vec3 L, vec4 vertSCO, vec3 difColor)
{
    vec3 colRes = Lambert(NormSCO, L, difColor);

    if (dot(NormSCO, L) < 0.0)
        return colRes;  // no specular on back-faces

    vec3 R = reflect(-L, NormSCO);
    vec3 V = normalize(-vertSCO.xyz);

    if (dot(R, V) < 0.0 || matshinFS == 0.0)
        return colRes;

    float shine = pow(max(0.0, dot(R, V)), matshinFS);
    return colRes + matspecFS * colFocus * shine;
}

void main(void)
{
    // Transform light position into view (camera) space
    vec3 lightPosSCO = vec3(View * vec4(lightPos, 1.0));
    vec3 L = normalize(lightPosSCO - vertexSCO.xyz);
    vec3 N = normalize(normalSCO);

    vec3 difColor;
    if (hasTexture == 1)
        difColor = texture(texMap, ftexCoord).rgb;
    else
        difColor = matdifFS;

    FragColor = vec4(Phong(N, L, vertexSCO, difColor), 1.0);
}
