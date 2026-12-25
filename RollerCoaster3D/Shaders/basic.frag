#version 330 core
in vec3 vPos;
in vec3 vNormal;
in vec2 vUV;
out vec4 FragColor;

uniform sampler2D uDiffMap1;    // ovo ime koristi klasa Mesh
uniform bool uUseTexture;
uniform vec3 uTint;             // bijela = bez promjene, zelena = pozlilo mu je

uniform vec3 uColor;            // boja objekta bez teksture
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform float uLightIntensity;
uniform vec3 uViewPos;          // polozaj kamere

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vPos);   // ka svjetlu
    vec3 V = normalize(uViewPos - vPos);    // ka kameri
    vec3 R = reflect(-L, N);                // odbijeni zrak

    float ambient = 0.25;
    float diffuse = max(dot(N, L), 0.0);
    float specular = 0.0;
    if (diffuse > 0.0)
        specular = 0.3 * pow(max(dot(V, R), 0.0), 32.0);

    vec3 light = uLightColor * uLightIntensity;
    vec3 base = uUseTexture ? texture(uDiffMap1, vUV).rgb * uTint : uColor;
    FragColor = vec4((ambient + diffuse) * light * base + specular * light, 1.0);
}
