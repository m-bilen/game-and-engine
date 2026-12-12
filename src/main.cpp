#include <iostream>
#include <cmath>
#include <SDL3/SDL.h>

struct Vec2 {
	float x = 0.0f;
	float y = 0.0f;
};

Vec2 operator+(Vec2 a, Vec2 b)
{
	return Vec2{ a.x + b.x, a.y + b.y };
}

Vec2 operator*(Vec2 v, float s) {
	return Vec2{ v.x * s, v.y * s };
}
Vec2 operator*(float s, Vec2 v) {
	return v * s;
}

float length(Vec2 v) {
	return std::sqrt(v.x * v.x + v.y * v.y);
}

Vec2 operator-(Vec2 a, Vec2 b) {
	return Vec2{ a.x - b.x , a.y - b.y };
}

float dot(Vec2 a, Vec2 b) {
	return a.x * b.x + a.y * b.y;
}

Vec2 normalize(Vec2 v) {
	float len = length(v);
	if (len == 0.0f) {
		return Vec2{};
	}
	return Vec2{ v.x / len, v.y / len };
}

int main()
{
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cout << "SDL_Init failed: " << SDL_GetError() << "\n";
		return 1;
	}
	SDL_Window* window = SDL_CreateWindow("game_and_engine", 1280, 720, 0);
	if (window == nullptr) {
		std::cout << "Window Failed: " << SDL_GetError() << "\n";
		SDL_Quit();
		return 1;
	}
	bool running = true;
	while (running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false;
			}
		}
		SDL_Delay(16);
		}
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}