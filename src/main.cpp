
#include "engine/Color.h"
#include <glad/glad.h>
#include "engine/Sdl.h"
#include "engine/Window.h"
#include <iostream>
#include "engine/Shader.h"
#include "engine/Mesh.h"

extern "C"
{
	__declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}


float sinirla(float deger, float en_az, float en_cok) {
	if (deger >= en_cok) {
		return deger = en_cok;
	}
	else if (deger <= en_az) {
		return deger = en_az;
	}
	else {
		return deger;
	}
}
	
int main()
{

	Sdl sdl;
	if (!sdl.ok())
	{
		return 1;
	}

	int genislik = 1280;
	int yukseklik = 720;
	float oran = (float)genislik / (float)yukseklik;
	Window window("game-and-engine", genislik, yukseklik);
	if (!window.isOpen())
	{
		return 1;
	}

	Color clearColor{ 0.10f, 0.12f, 0.18f, 1.0f };

	std::vector<float> koseler = {
		-0.5f, -0.5f,
		0.5f, -0.5f,
		0.5f, 0.5f,
		-0.5f, -0.5f,
		0.5f, 0.5f,
		-0.5f, 0.5f
	};

	Mesh kare(koseler);

	const char* vertexKaynak = R"(
		#version 460 core
		layout(location = 0) in vec2 aPos;	
		uniform vec2 uKonum;
		uniform float uOran;
		out vec2 vYerel;
		
		void main()
{	
	vYerel = aPos;
	vec2 p = aPos + uKonum;
	gl_Position = vec4(p.x / uOran, p.y, 0.0, 1.0);
}
	)";

	const char* fragmentKaynak = R"(
#version 460 core
in vec2 vYerel;
out vec4 FragColor;

void main()
{
	float mesafe = length(vYerel) - 0.4;
	if (mesafe > 0.0) discard;
	FragColor = vec4(1.0, 0.5, 0.2, 1.0);
}
			)";
	Shader shader(vertexKaynak, fragmentKaynak);
	shader.setFloat("uOran", oran);
	Vec2 konum;
	Uint64 oncekiZaman = SDL_GetTicksNS();
	float hiz = 0.5f;
	while (window.isOpen())
	{
		window.pollEvents();
		glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
		glClear(GL_COLOR_BUFFER_BIT);
		shader.use();
		Uint64 simdi = SDL_GetTicksNS();
		float delta = (float)(simdi - oncekiZaman) / 1000000000.0f;
		oncekiZaman = simdi;
		const bool* tuslar = SDL_GetKeyboardState(nullptr);
		Vec2 yon;
		yon.x = (float)(tuslar[SDL_SCANCODE_RIGHT] - tuslar[SDL_SCANCODE_LEFT]);
		yon.y = (float)(tuslar[SDL_SCANCODE_UP] - tuslar[SDL_SCANCODE_DOWN]);
		konum = konum + normalize(yon) * (hiz * delta);
		konum.x = sinirla(konum.x, -(oran - 0.5f), oran - 0.5f);
		konum.y = sinirla(konum.y, -0.5f, 0.5f);
		shader.setVec2("uKonum", konum);
		kare.draw();
		window.swapBuffers();
		
	}

	
	return 0;
}

