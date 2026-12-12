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

class Sdl
{
public:
	Sdl()
	{
		m_ok = SDL_Init(SDL_INIT_VIDEO);
		if (!m_ok)
		{
			std::cout << "SDL_INIT failed: " << SDL_GetError() << "\n";
		}
	}
	~Sdl() {
		if (m_ok)
		{
			SDL_Quit();
		}
	}
	Sdl(const Sdl&) = delete;
	Sdl& operator=(const Sdl&) = delete;
	bool ok() const
	{
		return m_ok;
	}
private:
	bool m_ok = false;
};


class Window
{
public:
	Window(const char* title, int width, int height)
	{
		m_window = SDL_CreateWindow(title, width, height, 0);
		if (m_window == nullptr)
		{
			std::cout << "Window failed: " << SDL_GetError() << "\n";
			return;
		}
		m_open = true;
	}

	~Window()
	{
		if (m_window != nullptr)
		{
			SDL_DestroyWindow(m_window);
		}
	}

	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	bool isOpen() const
	{
		return m_open;
	}

	void pollEvents()
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				m_open = false;
			}
		}
	}

private:
	SDL_Window* m_window = nullptr;
	bool m_open = false;
};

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