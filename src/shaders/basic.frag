#version 330 core
out vec4 FragColor;

uint hash(uint x)
{
	x ^= x >> 16;
	x *= 0x7feb352du;
	x ^= x >> 15;
	x *= 0x846ca68bu;
	x ^= x >> 16;
	return x;
}

float faceGrey()
{
	float t = float(hash(uint(gl_PrimitiveID)) & 0xFFFFu) / 65535.0;
	return mix(0.25, 0.75, t); // stay away from black and white: subtle shades
}

void main()
{
	float grey = faceGrey();
	FragColor = vec4(grey, grey, grey, 1.0);
}
