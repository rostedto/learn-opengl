#version 330 core

out vec4 fragColor;

in vec2 texPos;

uniform sampler2D floorTexture;

void main()
{
	fragColor = texture(floorTexture, texPos);
}
