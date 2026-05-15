#version 430 core

out vec4 FragColor;

in vec3 fcolor;
in vec2 ftexCoord;

in vec3 matambFS;
in vec3 matdifFS;
in vec3 matspecFS;
in float matshinFS;

in vec3 normalSCO;       // geometric normal in view space
in vec4 vertexSCO;       // vertex in view space

// TBN basis in view space (for normal mapping)
in vec3 tangentSCO;
in vec3 bitangentSCO;

uniform sampler2D texMap;    // diffuse texture  (unit 0)
uniform sampler2D bumpMap;   // normal map       (unit 1)
uniform int hasTexture;
uniform int hasBumpMap;

uniform vec3 lightPos;
uniform mat4 View;

// Ambient light intensity
vec3 llumAmbient = vec3(0.2, 0.2, 0.2);
vec3 colFocus    = vec3(1.0, 1.0, 1.0);  // white point light

vec3 Lambert(vec3 N, vec3 L, vec3 difColor)
{
    vec3 colRes = llumAmbient * matambFS;
    if (dot(L, N) > 0.0)
        colRes += colFocus * difColor * dot(L, N);
    return colRes;
}

vec3 Phong(vec3 N, vec3 L, vec4 vertSCO, vec3 difColor)
{
    vec3 colRes = Lambert(N, L, difColor);

    if (dot(N, L) < 0.0)
        return colRes;  // no specular on back-faces

    vec3 R = reflect(-L, N);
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

    // Resolve normal: use normal map if available, otherwise geometric normal
    vec3 N;
    if (hasBumpMap == 1)
    {
        // Sample the normal map and decode from [0,1] to [-1,1]
        vec3 normalTS = texture(bumpMap, ftexCoord).rgb * 2.0 - 1.0;

        // Build TBN matrix (columns are T, B, N all in view space)
        mat3 TBN = mat3(normalize(tangentSCO),
                        normalize(bitangentSCO),
                        normalize(normalSCO));

        // Rotate the tangent-space normal into view space
        N = normalize(TBN * normalTS);
    }
    else
    {
        N = normalize(normalSCO);
    }

    // Resolve diffuse colour: texture or per-vertex material
    vec3 difColor;
    if (hasTexture == 1)
        difColor = texture(texMap, ftexCoord).rgb;
    else
        difColor = matdifFS;

    FragColor = vec4(Phong(N, L, vertexSCO, difColor), 1.0);
}
