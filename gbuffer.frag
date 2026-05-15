#version 430 core

// --- G-buffer outputs ---
layout(location = 0) out vec3 gPosition;    // view-space position   (RGB16F)
layout(location = 1) out vec3 gNormal;      // resolved normal        (RGB16F)
layout(location = 2) out vec4 gAlbedoShin;  // diffuse rgb + shininess (RGBA16F)
layout(location = 3) out vec4 gSpecAmb;     // specular rgb + ambient  (RGBA8)

in vec2 ftexCoord;

in vec3 matambFS;
in vec3 matdifFS;
in vec3 matspecFS;
in float matshinFS;

in vec3 normalSCO;
in vec4 vertexSCO;

in vec3 tangentSCO;
in vec3 bitangentSCO;

uniform sampler2D texMap;
uniform sampler2D bumpMap;
uniform int hasTexture;
uniform int hasBumpMap;

void main(void)
{
    // --- Resolve normal ---
    vec3 N;
    if (hasBumpMap == 1)
    {
        vec3 normalTS = texture(bumpMap, ftexCoord).rgb * 2.0 - 1.0;
        mat3 TBN = mat3(normalize(tangentSCO),
                        normalize(bitangentSCO),
                        normalize(normalSCO));
        N = normalize(TBN * normalTS);
    }
    else
    {
        N = normalize(normalSCO);
    }

    // --- Resolve diffuse colour ---
    vec3 difColor;
    if (hasTexture == 1)
        difColor = texture(texMap, ftexCoord).rgb;
    else
        difColor = matdifFS;

    // --- Write G-buffer ---
    gPosition       = vertexSCO.xyz;
    gNormal         = N;
    gAlbedoShin.rgb = difColor;
    gAlbedoShin.a   = matshinFS;         // raw float, no normalisation needed (RGBA16F)
    gSpecAmb.rgb    = matspecFS;
    gSpecAmb.a      = matambFS.r;        // ambient packed as scalar (usually grey)
}
