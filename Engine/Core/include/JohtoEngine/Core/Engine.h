#pragma once

#include "JohtoEngine/Core/Window.h"
#include "JohtoEngine/Rendering/Renderer.h"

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
            Rendering::Renderer m_renderer;
    };
}