#include <iostream>
#include <cmath>
#include <SDL3/SDL.h>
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

	while (window.isOpen())
	{
		window.pollEvents();
		SDL_Delay(16);
	}

	return 0;
}

