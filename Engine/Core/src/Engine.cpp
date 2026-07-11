#include "JohtoEngine/Core/Engine.h"

#include <iostream>

#include <SDL.h>
#include <glad/glad.h>

namespace JohtoEngine::Core {
    Engine::Engine()
    {
    }

    Engine::~Engine()
    {
        SDL_Quit();
    }

    bool Engine::Initialize()
    {
        if (SDL_Init(SDL_INIT_VIDEO) != 0)
        {
            std::cerr << SDL_GetError() << std::endl;
            return false;
        }

        if (!m_window.Create("JohtoEngine", 1280, 720))
        {
            return false;
        }

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
        {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            return false;
        }

        glViewport(0, 0, 1280, 720);

        std::cout << "OpenGL Version: "
                << glGetString(GL_VERSION)
                << std::endl;

        return true;
    }

    void Engine::Run()
    {
        while (!m_window.ShouldClose())
        {
            m_window.PollEvents();

            glClearColor(1.0f, 0.0f, 1.0f, 0.1f);
            glClear(GL_COLOR_BUFFER_BIT);

            m_window.SwapBuffers();
        }
    }
}