#version 430 core

layout (location = 0) out vec3 gPosition;
layout (location = 1) out vec3 gNormal;
layout (location = 2) out vec4 gAlbedoSpec;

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

void main()
{
    // Store the fragment position vector in the first gbuffer texture
    gPosition = vertexSCO.xyz;
    
    // Resolve normal: use normal map if available, otherwise geometric normal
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
    // Store normal in gbuffer
    gNormal = N;
    
    // Resolve diffuse colour: texture or per-vertex material
    vec3 difColor;
    if (hasTexture == 1)
        difColor = texture(texMap, ftexCoord).rgb;
    else
        difColor = matdifFS;
        
    gAlbedoSpec.rgb = difColor;
    
    // Store specular power (matshinFS mapped to 0-1 range). 
    // Usually shininess ranges from 1 to ~256 or similar.
    gAlbedoSpec.a = (length(matspecFS) > 0.0) ? (matshinFS / 256.0) : 0.0;
}
