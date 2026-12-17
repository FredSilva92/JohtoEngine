#include "JohtoEngine/Core/Engine.h"

#include <string>

#include <glm/glm.hpp>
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
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        const float fovRadians = glm::radians(45.0f);
        m_camera = Rendering::Camera(fovRadians, 1280.0f / 720.0f, 0.1f, 100.0f);
        m_camera.SetPosition(glm::vec3(0.0f, 0.0f, 3.0f));

        m_transform = Rendering::Transform();
        m_transform.SetPosition(glm::vec3(0.0f, 0.0f, 0.0f));

        LOG_INFO(std::string("OpenGL version: ") +
                 reinterpret_cast<const char*>(glGetString(GL_VERSION)));

        if (!m_triangleShader.Load(
                "Assets/Shaders/Triangle.vert",
                "Assets/Shaders/Triangle.frag"))
        {
            LOG_ERROR("Failed to load triangle shaders: " + m_triangleShader.GetLastError());
            return false;
        }

        const float cubeVertices[] = {
            -0.5f, -0.5f, -0.5f,
             0.5f, -0.5f, -0.5f,
             0.5f,  0.5f, -0.5f,
            -0.5f,  0.5f, -0.5f,
            -0.5f, -0.5f,  0.5f,
             0.5f, -0.5f,  0.5f,
             0.5f,  0.5f,  0.5f,
            -0.5f,  0.5f,  0.5f,
        };

        const unsigned int cubeIndices[] = {
             0, 1, 2,  2, 3, 0,
             4, 7, 6,  6, 5, 4,
             0, 4, 5,  5, 1, 0,
             3, 2, 6,  6, 7, 3,
             0, 3, 7,  7, 4, 0,
             1, 5, 6,  6, 2, 1,
        };

        m_triangleVertexArray.Bind();
        m_triangleVertexBuffer.SetData(
            cubeVertices,
            sizeof(cubeVertices));
        m_triangleIndexBuffer.SetData(
            cubeIndices,
            sizeof(cubeIndices),
            36);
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

            if (m_input.IsKeyDown(Key::Escape))
            {
                m_window.RequestClose();
            }

            int windowWidth = m_window.GetWidth();
            int windowHeight = m_window.GetHeight();

            if (windowWidth > 0 && windowHeight > 0)
            {
                float aspectRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
                m_camera.SetAspectRatio(aspectRatio);
                m_renderer.setViewport(0, 0, windowWidth, windowHeight);
            }

            const float deltaTime = m_time.GetDeltaSeconds();
            m_transform.Rotate(glm::vec3(deltaTime * 0.5f, deltaTime * 0.5f, 0.0f));

            const glm::mat4 model = m_transform.GetModelMatrix();
            const glm::mat4 view = m_camera.GetViewMatrix();
            const glm::mat4 projection = m_camera.GetProjectionMatrix();
            const glm::mat4 mvp = projection * view * model;

            m_renderer.setClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            m_renderer.clear();

            m_triangleShader.Use();
            m_triangleShader.SetUniform("u_MVP", mvp);
            m_renderer.DrawIndexed(m_triangleVertexArray, m_triangleIndexBuffer, m_triangleShader);

            m_window.SwapBuffers();
        }
    }
}