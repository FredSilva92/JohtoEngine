#pragma once

#include "JohtoEngine/Core/Input.h"
#include "JohtoEngine/Core/Time.h"
#include "JohtoEngine/Core/Window.h"
#include "JohtoEngine/Rendering/Camera.h"
#include "JohtoEngine/Rendering/IndexBuffer.h"
#include "JohtoEngine/Rendering/Renderer.h"
#include "JohtoEngine/Rendering/Shader.h"
#include "JohtoEngine/Rendering/Transform.h"
#include "JohtoEngine/Rendering/VertexArray.h"
#include "JohtoEngine/Rendering/VertexBuffer.h"

namespace JohtoEngine::Core {
    class Engine
    {
        public:
            Engine();
            ~Engine();

            bool Initialize();

            void Run();

        private:
            Window m_window;
            Input m_input;
            Time m_time;
            Rendering::Renderer m_renderer;
            Rendering::Shader m_triangleShader;
            Rendering::VertexArray m_triangleVertexArray;
            Rendering::VertexBuffer m_triangleVertexBuffer;
            Rendering::IndexBuffer m_triangleIndexBuffer;
            Rendering::Camera m_camera;
            Rendering::Transform m_transform;
    };
}