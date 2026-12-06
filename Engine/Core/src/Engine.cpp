#include "JohtoEngine/Core/Engine.h"

#include <string>

#include <SDL.h>
#include <glad/glad.h>

#include "JohtoEngine/Core/Log.h"
#include "JohtoEngine/Rendering/Renderer.h"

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
            LOG_ERROR(std::string("Failed to initialize SDL: ") + SDL_GetError());
            return false;
        }

        LOG_INFO("SDL initialized.");

        if (!m_window.Create("JohtoEngine", 1280, 720))
        {
            return false;
        }

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
        {
            LOG_ERROR("Failed to initialize GLAD.");
            return false;
        }

        m_renderer.setViewport(0, 0, 1280, 720);

        LOG_INFO(std::string("OpenGL version: ") +
                 reinterpret_cast<const char*>(glGetString(GL_VERSION)));

        if (!m_triangleShader.Load(
                "Assets/Shaders/Triangle.vert",
                "Assets/Shaders/Triangle.frag"))
        {
            LOG_ERROR("Failed to load triangle shaders: " + m_triangleShader.GetLastError());
            return false;
        }

        const float triangleVertices[] = {
             0.0f,  0.5f, 0.0f,
            -0.5f, -0.5f, 0.0f,
             0.5f, -0.5f, 0.0f,
        };

        const unsigned int triangleIndices[] = {
            0, 1, 2,
        };

        m_triangleVertexArray.Bind();
        m_triangleVertexBuffer.SetData(
            triangleVertices,
            sizeof(triangleVertices));
        m_triangleIndexBuffer.SetData(
            triangleIndices,
            sizeof(triangleIndices),
            3);
        m_triangleVertexArray.SetAttribute(
            Rendering::VertexAttribute{
                0,
                3,
                GL_FLOAT,
                3 * static_cast<GLsizei>(sizeof(float)),
                0,
                GL_FALSE,
            });
        Rendering::IndexBuffer::Unbind();
        Rendering::VertexBuffer::Unbind();
        Rendering::VertexArray::Unbind();

        return true;
    }

    void Engine::Run()
    {
        while (!m_window.ShouldClose())
        {
            m_time.BeginFrame();
            m_input.BeginFrame();

            m_window.PollEvents(m_input);

            if (m_input.IsKeyPressed(Key::Escape))
            {
                m_window.RequestClose();
            }

            const float deltaTime = m_time.GetDeltaSeconds();
            (void)deltaTime;

            m_renderer.setClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            m_renderer.clear();
            m_renderer.DrawIndexed(m_triangleVertexArray, m_triangleIndexBuffer, m_triangleShader);

            m_window.SwapBuffers();
        }
    }
}