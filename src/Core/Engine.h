#pragma once
#include "Window.h"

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