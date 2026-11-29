#include "JohtoEngine/Rendering/Shader.h"

#include <fstream>
#include <iostream>
#include <sstream>

namespace
{
    std::string ReadFile(const std::string& path)
    {
        std::ifstream file(path);
        if (!file)
        {
            std::cerr << "Failed to open shader file: " << path << '\n';
            return {};
        }

        std::ostringstream contents;
        contents << file.rdbuf();
        return contents.str();
    }

    GLuint CompileShader(GLenum type, const std::string& source)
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

        std::cerr << "Failed to compile "
                  << (type == GL_VERTEX_SHADER ? "vertex" : "fragment")
                  << " shader:\n" << log << '\n';
        glDeleteShader(shader);
        return 0;
    }
}

namespace JohtoEngine::Rendering  {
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

    bool Shader::Load(const std::string& vertexPath, const std::string& fragmentPath)
    {
        if (m_id != 0)
        {
            glDeleteProgram(m_id);
            m_id = 0;
        }

        CreateProgram(vertexPath, fragmentPath);
        return m_id != 0;
    }

    void Shader::Use() const
    {
        glUseProgram(m_id);
    }

    void Shader::Validate() const
    {
        if (m_id == 0)
        {
            return;
        }

        glValidateProgram(m_id);

        GLint validated = GL_FALSE;
        glGetProgramiv(m_id, GL_VALIDATE_STATUS, &validated);
        if (validated == GL_TRUE)
        {
            return;
        }

        GLint logLength = 0;
        glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<std::size_t>(logLength), '\0');
        if (logLength > 0)
        {
            glGetProgramInfoLog(m_id, logLength, nullptr, log.data());
        }

        std::cerr << "Failed to validate shader program:\n" << log << '\n';
    }

    void Shader::CreateProgram(const std::string& vertexPath, const std::string& fragmentPath)
    {
        const std::string vertexSource = ReadFile(vertexPath);
        const std::string fragmentSource = ReadFile(fragmentPath);

        if (vertexSource.empty() || fragmentSource.empty())
        {
            if (m_id != 0)
            {
                glDeleteProgram(m_id);
                m_id = 0;
            }
            return;
        }

        Compile(vertexSource, fragmentSource);
    }

    void Shader::Compile(const std::string& vertexSource, const std::string& fragmentSource)
    {
        const GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
        if (vertexShader == 0)
        {
            return;
        }

        const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);
        if (fragmentShader == 0)
        {
            glDeleteShader(vertexShader);
            return;
        }

        m_id = glCreateProgram();
        
        if (m_id == 0)
        {
            std::cerr << "Failed to create shader program\n";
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
            std::cerr << "Failed to link shader program:\n" << log << '\n';
            glDeleteProgram(m_id);
            m_id = 0;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }
}