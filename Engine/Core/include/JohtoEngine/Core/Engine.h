#pragma once

#include "JohtoEngine/Core/Window.h"

class Engine
{
    public:
        Engine();
        ~Engine();

        bool Initialize();

        void Run();

    private:
        Window m_window;
};