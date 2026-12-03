#pragma once

#include <string>

namespace JohtoEngine::Core
{
    enum class LogLevel
    {
        Trace,
        Info,
        Warning,
        Error,
    };

    void Log(LogLevel level, const std::string& message);

#define LOG_TRACE(message) ::JohtoEngine::Core::Log(\
    ::JohtoEngine::Core::LogLevel::Trace, message)
#define LOG_INFO(message) ::JohtoEngine::Core::Log(\
    ::JohtoEngine::Core::LogLevel::Info, message)
#define LOG_WARNING(message) ::JohtoEngine::Core::Log(\
    ::JohtoEngine::Core::LogLevel::Warning, message)
#define LOG_ERROR(message) ::JohtoEngine::Core::Log(\
    ::JohtoEngine::Core::LogLevel::Error, message)
}
