#pragma once

#include <string>
#include <SDL.h>

namespace JohtoEngine::Core {
    class Window
    {
        public:
            Window();
            ~Window();

            bool Create(const std::string& title, int width, int height);

            void PollEvents();
            void SwapBuffers();

            bool ShouldClose() const;

            SDL_Window* GetSDLWindow() const;
            SDL_GLContext GetContext() const;

        private:
            SDL_Window* m_window;
            SDL_GLContext m_context;
            
            bool m_shouldClose;
    };
}