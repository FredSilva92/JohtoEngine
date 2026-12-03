#include "JohtoEngine/Core/Log.h"

#include <iostream>

namespace JohtoEngine::Core
{
    void Log(LogLevel level, const std::string& message)
    {
        switch (level)
        {
            case LogLevel::Trace:
            case LogLevel::Info:
                std::cout << "[INFO] " << message << '\n';
                break;

            case LogLevel::Warning:
                std::cerr << "[WARNING] " << message << '\n';
                break;

            case LogLevel::Error:
                std::cerr << "[ERROR] " << message << '\n';
                break;
        }
    }
}
