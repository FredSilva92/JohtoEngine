#include "JohtoEngine/Rendering/Shader.h"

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
}