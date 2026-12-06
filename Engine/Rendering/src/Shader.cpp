#include "JohtoEngine/Rendering/Shader.h"

#include <fstream>
#include <sstream>

#include <glm/gtc/type_ptr.hpp>

namespace
{
    std::string ReadFile(const std::string& path, std::string& error)
    {
        std::ifstream file(path);
        if (!file)
        {
            error = "Failed to open shader file: " + path;
            return {};
        }

        std::ostringstream contents;
        contents << file.rdbuf();
        if (file.bad())
        {
            error = "Failed to read shader file: " + path;
            return {};
        }
        return contents.str();
    }

    GLuint CompileShader(GLenum type, const std::string& source, std::string& error)
    {
        const GLuint shader = glCreateShader(type);
        const char* sourceData = source.c_str();
        glShaderSource(shader, 1, &sourceData, nullptr);
        glCompileShader(shader);

        GLint compiled = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
        if (compiled == GL_TRUE)
        {
            return shader;
        }

        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<std::size_t>(logLength), '\0');
        if (logLength > 0)
        {
            glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        }

        error = std::string("Failed to compile ")
              + (type == GL_VERTEX_SHADER ? "vertex" : "fragment")
              + " shader:\n" + log;
        glDeleteShader(shader);
        return 0;
    }
}

namespace JohtoEngine::Rendering {
    Shader::Shader()
        : m_id(0)
    {
    }

    Shader::~Shader()
    {
        if (m_id != 0)
        {
            glDeleteProgram(m_id);
        }
    }

    Shader::Shader(Shader&& other) noexcept
        : m_id(other.m_id),
          m_uniformLocations(std::move(other.m_uniformLocations)),
          m_lastError(std::move(other.m_lastError))
    {
        other.m_id = 0;
    }

    Shader& Shader::operator=(Shader&& other) noexcept
    {
        if (this != &other)
        {
            if (m_id != 0)
            {
                glDeleteProgram(m_id);
            }

            m_id = other.m_id;
            m_uniformLocations = std::move(other.m_uniformLocations);
            m_lastError = std::move(other.m_lastError);
            other.m_id = 0;
        }
        return *this;
    }

    bool Shader::Load(const std::string& vertexPath, const std::string& fragmentPath)
    {
        m_lastError.clear();
        ClearUniformCache();

        if (m_id != 0)
        {
            glDeleteProgram(m_id);
            m_id = 0;
        }

        CreateProgram(vertexPath, fragmentPath);
        if (m_id == 0 && m_lastError.empty())
        {
            m_lastError = "Failed to create shader program";
        }
        return m_id != 0;
    }

    void Shader::Use() const
    {
        if (m_id != 0)
        {
            glUseProgram(m_id);
        }
    }

    void Shader::Validate()
    {
        if (m_id == 0)
        {
            m_lastError = "Cannot validate an uninitialized shader program";
            return;
        }

        glValidateProgram(m_id);

        GLint validated = GL_FALSE;
        glGetProgramiv(m_id, GL_VALIDATE_STATUS, &validated);
        if (validated == GL_TRUE)
        {
            m_lastError.clear();
            return;
        }

        GLint logLength = 0;
        glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<std::size_t>(logLength), '\0');
        if (logLength > 0)
        {
            glGetProgramInfoLog(m_id, logLength, nullptr, log.data());
        }
        m_lastError = "Failed to validate shader program:\n" + log;
    }

    GLint Shader::GetUniformLocation(const std::string& name)
    {
        if (m_id == 0)
        {
            return -1;
        }

        const auto found = m_uniformLocations.find(name);
        if (found != m_uniformLocations.end())
        {
            return found->second;
        }

        const GLint location = glGetUniformLocation(m_id, name.c_str());
        m_uniformLocations.emplace(name, location);
        return location;
    }

    void Shader::ClearUniformCache()
    {
        m_uniformLocations.clear();
    }

    void Shader::SetUniform(const std::string& name, int value)
    {
        SetUniformInt(name, value);
    }

    void Shader::SetUniform(const std::string& name, float value)
    {
        SetUniformFloat(name, value);
    }

    void Shader::SetUniform(const std::string& name, const glm::vec2& value)
    {
        SetUniformVec2(name, value);
    }

    void Shader::SetUniform(const std::string& name, const glm::vec3& value)
    {
        SetUniformVec3(name, value);
    }

    void Shader::SetUniform(const std::string& name, const glm::vec4& value)
    {
        SetUniformVec4(name, value);
    }

    void Shader::SetUniform(const std::string& name, const glm::mat4& value)
    {
        SetUniformMat4(name, value);
    }

    void Shader::SetUniformInt(const std::string& name, int value)
    {
        Use();
        const GLint location = GetUniformLocation(name);
        if (location != -1)
        {
            glUniform1i(location, value);
        }
    }

    void Shader::SetUniformFloat(const std::string& name, float value)
    {
        Use();
        const GLint location = GetUniformLocation(name);
        if (location != -1)
        {
            glUniform1f(location, value);
        }
    }

    void Shader::SetUniformVec2(const std::string& name, const glm::vec2& value)
    {
        Use();
        const GLint location = GetUniformLocation(name);
        if (location != -1)
        {
            glUniform2fv(location, 1, glm::value_ptr(value));
        }
    }

    void Shader::SetUniformVec3(const std::string& name, const glm::vec3& value)
    {
        Use();
        const GLint location = GetUniformLocation(name);
        if (location != -1)
        {
            glUniform3fv(location, 1, glm::value_ptr(value));
        }
    }

    void Shader::SetUniformVec4(const std::string& name, const glm::vec4& value)
    {
        Use();
        const GLint location = GetUniformLocation(name);
        if (location != -1)
        {
            glUniform4fv(location, 1, glm::value_ptr(value));
        }
    }

    void Shader::SetUniformMat4(const std::string& name, const glm::mat4& value)
    {
        Use();
        const GLint location = GetUniformLocation(name);
        if (location != -1)
        {
            glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
        }
    }

    GLuint Shader::GetId() const
    {
        return m_id;
    }

    const std::string& Shader::GetLastError() const
    {
        return m_lastError;
    }

    void Shader::CreateProgram(const std::string& vertexPath, const std::string& fragmentPath)
    {
        const std::string vertexSource = ReadFile(vertexPath, m_lastError);
        if (!m_lastError.empty())
        {
            return;
        }

        const std::string fragmentSource = ReadFile(fragmentPath, m_lastError);
        if (!m_lastError.empty())
        {
            return;
        }

        if (vertexSource.empty() || fragmentSource.empty())
        {
            m_lastError = "Shader source is empty: " + vertexPath + " and " + fragmentPath;
            return;
        }

        Compile(vertexSource, fragmentSource);
    }

    void Shader::Compile(const std::string& vertexSource, const std::string& fragmentSource)
    {
        const GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource, m_lastError);
        if (vertexShader == 0)
        {
            return;
        }

        const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource, m_lastError);
        if (fragmentShader == 0)
        {
            glDeleteShader(vertexShader);
            return;
        }

        m_id = glCreateProgram();
        if (m_id == 0)
        {
            m_lastError = "Failed to create shader program";
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
            return;
        }

        glAttachShader(m_id, vertexShader);
        glAttachShader(m_id, fragmentShader);
        glLinkProgram(m_id);

        GLint linked = GL_FALSE;
        glGetProgramiv(m_id, GL_LINK_STATUS, &linked);
        if (linked != GL_TRUE)
        {
            GLint logLength = 0;
            glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &logLength);
            std::string log(static_cast<std::size_t>(logLength), '\0');
            if (logLength > 0)
            {
                glGetProgramInfoLog(m_id, logLength, nullptr, log.data());
            }
            m_lastError = "Failed to link shader program:\n" + log;
            glDeleteProgram(m_id);
            m_id = 0;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }
}