#pragma once

#include <string>
#include <SDL.h>

#include "JohtoEngine/Core/Input.h"

namespace JohtoEngine::Core {
    class Window
    {
        public:
            Window();
            ~Window();

            bool Create(const std::string& title, int width, int height);

            void PollEvents(Input& input);
            void SwapBuffers();
            void RequestClose();

            bool ShouldClose() const;

            int GetWidth() const;
            int GetHeight() const;

            SDL_Window* GetSDLWindow() const;
            SDL_GLContext GetContext() const;

        private:
            SDL_Window* m_window;
            SDL_GLContext m_context;
            
            bool m_shouldClose;
    };
}