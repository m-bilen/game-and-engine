#version 460 core
in vec2 vYerel;
out vec4 FragColor;

void main()
{
	float mesafe = length(vYerel) - 0.4;
	if (mesafe > 0.0) discard;
	FragColor = vec4(1.0, 0.5, 0.2, 1.0);
}