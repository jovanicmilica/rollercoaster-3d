#version 330 core
layout(location = 0) in vec2 aPos;   // tjeme jedinicnog kvadrata (0..1)

uniform vec4 uRect;                  // x, y, sirina, visina (ekran ide od -1 do 1)

out vec2 vUV;

void main()
{
    vUV = aPos;
    gl_Position = vec4(uRect.xy + aPos * uRect.zw, 0.0, 1.0);
}
