#include "engine/Window.h"
#include <iostream>
#include <glad/glad.h>

void APIENTRY glDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam)
{
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
    {
        return;
    }
    std::cout << "[OpenGL]" << message << "\n";
}

Window::Window(const char* title, int width, int height)
{
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);

    m_window = SDL_CreateWindow(title, width, height, SDL_WINDOW_OPENGL);
    if (m_window == nullptr)
    {
        std::cout << "Window failed: " << SDL_GetError() << "\n";
        return;
    }

    m_glContext = SDL_GL_CreateContext(m_window);
    if (m_glContext == nullptr)
    {
        std::cout << "OpenGL context failed: " << SDL_GetError() << "\n";
        return;
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        std::cout << "glad failed to load OpenGL\n";
        return;
    }

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(glDebugCallback, nullptr);
    std::cout << "GPU: " << glGetString(GL_RENDERER) << "\n";
    std::cout << "OpenGL: " << glGetString(GL_VERSION) << "\n";
    SDL_GL_SetSwapInterval(1);

    m_open = true;
}

Window::~Window()
{
    if (m_glContext != nullptr) {
        SDL_GL_DestroyContext(m_glContext);
    }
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
void Window::swapBuffers() {
    SDL_GL_SwapWindow(m_window);
}

