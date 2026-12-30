#version 330 core

out vec4 fragColor;

in vec2 texPos;

uniform sampler2D texture1;
uniform sampler2D texture2;

void main()
{
	fragColor = mix(
				texture(texture1, vec2(1 - texPos.x, texPos.y)),
				texture(texture2, texPos),
				0.5
			);
}
