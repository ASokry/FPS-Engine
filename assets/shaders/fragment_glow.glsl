#version 330 core

uniform vec3 color;

out vec4 FragColor;

void main()
{
    // Not affected by light, so it looks like it glows
    FragColor = vec4(color, 1.0);
}