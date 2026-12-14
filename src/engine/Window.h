#pragma once
#include <SDL3/SDL.h>
class Window {
public: Window(const char* title, int width, int height);
	  ~Window();
	  bool isOpen() const;
	  void pollEvents();
	  void swapBuffers();
	  Window(const Window&) = delete;
	  Window& operator=(const Window&) = delete;
private:
	SDL_Window* m_window = nullptr;
	bool m_open = false;
	SDL_GLContext m_glContext = nullptr;

};