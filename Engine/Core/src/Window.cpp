#include "JohtoEngine/Core/Window.h"

#include <iostream>

#include <glad/glad.h>

namespace JohtoEngine::Core {
    Window::Window()
        : m_window(nullptr),
        m_context(nullptr),
        m_shouldClose(false)
    {
    }

    Window::~Window()
    {
        if (m_context)
            SDL_GL_DeleteContext(m_context);

        if (m_window)
            SDL_DestroyWindow(m_window);
    }

    bool Window::Create(const std::string& title, int width, int height)
    {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                            SDL_GL_CONTEXT_PROFILE_CORE);

        m_window = SDL_CreateWindow(
            title.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            width,
            height,
            SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);

        if (!m_window)
        {
            std::cerr << SDL_GetError() << std::endl;
            return false;
        }

        m_context = SDL_GL_CreateContext(m_window);

        if (!m_context)
        {
            std::cerr << SDL_GetError() << std::endl;
            return false;
        }

        SDL_GL_SetSwapInterval(1);

        return true;
    }

    void Window::PollEvents()
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_QUIT:
                    m_shouldClose = true;
                    break;

                case SDL_WINDOWEVENT:

                    if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
                    {
                        glViewport(
                            0,
                            0,
                            event.window.data1,
                            event.window.data2);
                    }

                    break;
            }
        }
    }

    void Window::SwapBuffers()
    {
        SDL_GL_SwapWindow(m_window);
    }

    bool Window::ShouldClose() const
    {
        return m_shouldClose;
    }

    SDL_Window* Window::GetSDLWindow() const
    {
        return m_window;
    }

    SDL_GLContext Window::GetContext() const
    {
        return m_context;
    }
}