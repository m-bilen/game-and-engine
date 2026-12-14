#include "engine/Window.h"
#include <iostream>

Window::Window(const char* title, int width, int height)
{
    m_window = SDL_CreateWindow(title, width, height, 0);
    if (m_window == nullptr)
    {
        std::cout << "Window failed: " << SDL_GetError() << "\n";
        return;
    }
    m_open = true;
}

Window::~Window()
{
    if (m_window != nullptr)
    {
        SDL_DestroyWindow(m_window);
    }
}

bool Window::isOpen() const
{
    return m_open;
}

void Window::pollEvents()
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