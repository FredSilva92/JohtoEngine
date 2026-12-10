#include "JohtoEngine/Core/Window.h"

#include <string>

#include <glad/glad.h>

#include "JohtoEngine/Core/Log.h"

namespace JohtoEngine::Core {
    namespace
    {
        Key MapKey(SDL_Scancode scancode)
        {
            switch (scancode)
            {
                case SDL_SCANCODE_ESCAPE:
                    return Key::Escape;
                case SDL_SCANCODE_A:
                    return Key::A;
                case SDL_SCANCODE_D:
                    return Key::D;
                case SDL_SCANCODE_W:
                    return Key::W;
                case SDL_SCANCODE_S:
                    return Key::S;
                default:
                    return Key::Escape;
            }
        }

        bool IsSupportedKey(SDL_Scancode scancode)
        {
            return scancode == SDL_SCANCODE_ESCAPE ||
                   scancode == SDL_SCANCODE_A ||
                   scancode == SDL_SCANCODE_D ||
                   scancode == SDL_SCANCODE_W ||
                   scancode == SDL_SCANCODE_S;
        }
    }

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
            LOG_ERROR(std::string("Failed to create SDL window: ") + SDL_GetError());
            return false;
        }

        m_context = SDL_GL_CreateContext(m_window);

        if (!m_context)
        {
            LOG_ERROR(std::string("Failed to create OpenGL context: ") + SDL_GetError());
            return false;
        }

        LOG_INFO("SDL window and OpenGL context created.");
        SDL_GL_SetSwapInterval(1);

        return true;
    }

    void Window::PollEvents(Input& input)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_QUIT:
                    m_shouldClose = true;
                    break;

                case SDL_KEYDOWN:
                    if (!event.key.repeat)
                    {
                        const SDL_Scancode scancode = event.key.keysym.scancode;
                        if (IsSupportedKey(scancode))
                        {
                            input.SetKeyState(MapKey(scancode), true);
                        }
                    }
                    break;

                case SDL_KEYUP:
                {
                    const SDL_Scancode scancode = event.key.keysym.scancode;
                    if (IsSupportedKey(scancode))
                    {
                        input.SetKeyState(MapKey(scancode), false);
                    }
                    break;
                }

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

    void Window::RequestClose()
    {
        m_shouldClose = true;
    }

    bool Window::ShouldClose() const
    {
        return m_shouldClose;
    }

    int Window::GetWidth() const
    {
        int width = 0;
        if (m_window)
        {
            SDL_GetWindowSize(m_window, &width, nullptr);
        }
        return width;
    }

    int Window::GetHeight() const
    {
        int height = 0;
        if (m_window)
        {
            SDL_GetWindowSize(m_window, nullptr, &height);
        }
        return height;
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