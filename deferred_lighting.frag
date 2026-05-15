#version 430 core

out vec4 FragColor;

in vec2 ftexCoord;

// G-buffer samplers
uniform sampler2D gPosition;    // RGB16F  — view-space position
uniform sampler2D gNormal;      // RGB16F  — resolved normal
uniform sampler2D gAlbedoShin;  // RGBA16F — diffuse rgb + shininess
uniform sampler2D gSpecAmb;     // RGBA8   — specular rgb + ambient scalar

// Light definition (view-space positions)
struct LightData {
    vec3  position;   // view space
    vec3  color;
    float intensity;
};

uniform LightData lights[4];
uniform int       numLights;

// ---------- Phong for a single light ----------
vec3 Phong(vec3 pos, vec3 N, vec3 difColor, vec3 specColor,
           float shininess, float ambient, LightData light)
{
    // Ambient term
    vec3 result = vec3(ambient) * difColor;

    vec3 L = normalize(light.position - pos);
    float NdotL = dot(N, L);
    if (NdotL <= 0.0)
        return result;

    // Diffuse
    result += light.color * light.intensity * difColor * NdotL;

    // Specular
    if (shininess > 0.0)
    {
        vec3  V     = normalize(-pos);       // camera is at origin in view space
        vec3  R     = reflect(-L, N);
        float RdotV = max(0.0, dot(R, V));
        if (RdotV > 0.0)
            result += specColor * light.color * light.intensity
                      * pow(RdotV, shininess);
    }

    return result;
}

void main(void)
{
    // --- Unpack G-buffer ---
    vec3  pos       = texture(gPosition,   ftexCoord).rgb;
    vec3  N         = normalize(texture(gNormal,     ftexCoord).rgb);
    vec3  difColor  = texture(gAlbedoShin, ftexCoord).rgb;
    float shininess = texture(gAlbedoShin, ftexCoord).a;
    vec3  specColor = texture(gSpecAmb,    ftexCoord).rgb;
    float ambient   = texture(gSpecAmb,    ftexCoord).a;

    // --- Accumulate lighting from all lights ---
    vec3 result = vec3(0.0);
    for (int i = 0; i < numLights; i++)
        result += Phong(pos, N, difColor, specColor, shininess, ambient, lights[i]);

    FragColor = vec4(result, 1.0);
}
