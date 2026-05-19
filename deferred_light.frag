#version 430 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedoSpec;

uniform vec3 lightPos; // in view space

uniform int mode; // 1: Normals, 2: Position, 3: Albedo, 4: Lighting

vec3 llumAmbient = vec3(0.2, 0.2, 0.2);
vec3 colFocus    = vec3(1.0, 1.0, 1.0);  // white point light

void main()
{
    // Retrieve data from gbuffer
    vec3 FragPos = texture(gPosition, TexCoords).rgb;
    vec3 Normal = texture(gNormal, TexCoords).rgb;
    vec3 Diffuse = texture(gAlbedoSpec, TexCoords).rgb;
    float SpecularPower = texture(gAlbedoSpec, TexCoords).a * 256.0; // unpacking
    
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

    if (length(Normal) < 0.1) discard;

    vec3 L = normalize(lightPos - FragPos);
    vec3 N = normalize(Normal);
    
    vec3 colRes = llumAmbient * Diffuse; 
    
    // diffuse
    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = colFocus * Diffuse * diff;
    
    // specular
    vec3 specular = vec3(0.0);
    if (diff > 0.0 && SpecularPower > 0.0)
    {
        vec3 V = normalize(-FragPos);
        vec3 R = reflect(-L, N);
        float spec = pow(max(dot(R, V), 0.0), SpecularPower);
        specular = colFocus * spec; // Assuming white specular material
    }
    
    FragColor = vec4(colRes + diffuse + specular, 1.0);
}
