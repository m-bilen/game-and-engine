#include <iostream>
#include <cmath>
#include "engine/Color.h"
#include <glad/glad.h>
#include "engine/Sdl.h"
#include "engine/Window.h"
	
int main()
{

	Sdl sdl;
	if (!sdl.ok())
	{
		return 1;
	}

	Window window("game-and-engine", 1280, 720);
	if (!window.isOpen())
	{
		return 1;
	}

	Color clearColor{ 0.10f, 0.12f, 0.18f, 1.0f };

	while (window.isOpen())
	{
		window.pollEvents();
		glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
		glClear(GL_COLOR_BUFFER_BIT);
		window.swapBuffers();
		
	}

	return 0;
}

