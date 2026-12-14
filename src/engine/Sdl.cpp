#include "engine/Sdl.h"
#include <SDL3/SDL.h>
#include <iostream>

Sdl::Sdl() {
	m_ok = SDL_Init(SDL_INIT_VIDEO);
	if (!m_ok) {
		std::cout << "SDL_Init failed: " << SDL_GetError() << "\n";
	}
}

	Sdl::~Sdl() {
		if (m_ok) {
			SDL_Quit();
		}
	}
	bool Sdl::ok() const {
		return m_ok;
	}
