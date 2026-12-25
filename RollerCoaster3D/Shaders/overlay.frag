#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform vec4 uColor;                 // cetvrti broj je providnost
uniform sampler2D uTexture;
uniform bool uUseTexture;

void main()
{
    FragColor = uUseTexture ? texture(uTexture, vUV) * uColor : uColor;
}
