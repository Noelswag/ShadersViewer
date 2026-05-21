#version 430 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedoSpec;

uniform vec3 lightPos; // in view space
uniform vec3 lightDir; // in view space
uniform int mode; // 1: Normals, 2: Position, 3: Albedo, 4: Lighting

vec3 llumAmbient = vec3(0.2, 0.2, 0.2);
vec3 colFocus    = vec3(1.0, 1.0, 1.0);  // spotlight color

uniform float cutoff;
uniform float outerCutoff;
const int numSteps = 40;

uniform float extinction;
uniform float scatteringFactor;
uniform float spotlightBrightness;
uniform float ambientBrightness;

void main()
{
    // Retrieve data from gbuffer
    vec3 FragPos = texture(gPosition, TexCoords).rgb;
    vec3 Normal = texture(gNormal, TexCoords).rgb;
    vec3 Diffuse = texture(gAlbedoSpec, TexCoords).rgb;
    float SpecularPower = texture(gAlbedoSpec, TexCoords).a * 256.0; // unpacking
    
    vec3 colFocusScaled = colFocus * spotlightBrightness;
    
    if (mode == 1) {
        FragColor = vec4(abs(Normal), 1.0);
        return;
    } else if (mode == 2) {
        // Use abs() so negative coordinates (like -Z in view space) don't get clamped to black!
        // X = Red, Y = Green, Z (Depth) = Blue.
        FragColor = vec4(abs(FragPos) / 5.0, 1.0);
        return;
    } else if (mode == 3) {
        FragColor = vec4(Diffuse, 1.0);
        return;
    }

    vec3 skyColor = vec3(0.5, 0.7, 1.0);
    vec3 surfaceColor = skyColor;
    float rayLength = 0.0;
    bool hasGeometry = (length(Normal) >= 0.1);

    if (hasGeometry)
    {
        vec3 L = normalize(lightPos - FragPos);
        vec3 N = normalize(Normal);
        
        vec3 D = normalize(lightDir);
        float theta = dot(normalize(FragPos - lightPos), D);
        float epsilon = cutoff - outerCutoff;
        float spotlightIntensity = clamp((theta - outerCutoff) / epsilon, 0.0, 1.0);
        
        float d = length(lightPos - FragPos);
        float attenuation = 1.0 / (1.0 + 0.05 * d + 0.01 * d * d);
        
        vec3 ambient = llumAmbient * ambientBrightness * Diffuse;
        
        float diff = max(dot(N, L), 0.0);
        vec3 diffuse = colFocusScaled * Diffuse * diff * spotlightIntensity * attenuation;
        
        vec3 specular = vec3(0.0);
        if (diff > 0.0 && SpecularPower > 0.0)
        {
            vec3 V = normalize(-FragPos);
            vec3 R = reflect(-L, N);
            float spec = pow(max(dot(R, V), 0.0), SpecularPower);
            specular = colFocusScaled * spec * spotlightIntensity * attenuation;
        }
        
        surfaceColor = ambient + diffuse + specular;
        rayLength = length(FragPos);
    }

    vec3 rayStart = vec3(0.0);
    vec3 rayDir = hasGeometry ? normalize(FragPos) : vec3(0.0);
    vec3 volumetricColor = vec3(0.0);
    float surfaceVisibility = 1.0;

    if (rayLength > 0.0)
    {
        float stepSize = rayLength / float(numSteps);
        vec3 D = normalize(lightDir);
        
        for (int i = 0; i < numSteps; i++)
        {
            float t = (float(i) + 0.5) * stepSize;
            vec3 p = rayStart + rayDir * t;
            
            vec3 L_vec = p - lightPos;
            float d_light = length(L_vec);
            vec3 L = normalize(L_vec);
            
            float theta = dot(L, D);
            float epsilon = cutoff - outerCutoff;
            float intensity = clamp((theta - outerCutoff) / epsilon, 0.0, 1.0);
            
            float attenuation = 1.0 / (1.0 + 0.05 * d_light + 0.01 * d_light * d_light);
            
            float transLight = exp(-extinction * d_light);
            float transCam = exp(-extinction * t);
            
            volumetricColor += colFocusScaled * intensity * attenuation * transLight * transCam * stepSize;
        }
        
        surfaceVisibility = exp(-extinction * rayLength);
    }
    
    vec3 finalColor = surfaceColor * surfaceVisibility + volumetricColor * scatteringFactor;
    FragColor = vec4(finalColor, 1.0);
}
