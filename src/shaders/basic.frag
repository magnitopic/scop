#version 330 core
out vec4 FragColor;
in vec2 texCoord;
in vec4 materialColor;

uniform sampler2D image;
uniform float textureMix; // 0: colours, 1: texture

uint hash(uint x)
{
	x ^= x >> 16;
	x *= 0x7feb352du;
	x ^= x >> 15;
	x *= 0x846ca68bu;
	x ^= x >> 16;
	return x;
}

// A random value for each triangle
float faceRandom()
{
	return float(hash(uint(gl_PrimitiveID)) & 0xFFFFu) / 65535.0;
}

vec3 faceColor()
{
	float t = faceRandom();

	// if not colour given use shades of gray
	if (materialColor.a < 0.5)
		return vec3(mix(0.25, 0.75, t));

	vec3 base = max(materialColor.rgb, vec3(0.08)); // pure black would hide the faces
	float brightest = max(base.r, max(base.g, base.b));
	float high = min(1.2, 1.0 / brightest);
	return base * mix(high * 0.65, high, t);
}

void main()
{
	vec4 color = vec4(faceColor(), 1.0);
	FragColor = mix(color, texture(image, texCoord), textureMix);
}
