#include "JohtoEngine/Rendering/VertexArray.h"

namespace JohtoEngine::Rendering
{
    VertexArray::VertexArray()
        : m_id(0)
    {
        glGenVertexArrays(1, &m_id);
    }

    VertexArray::~VertexArray()
    {
        if (m_id != 0)
        {
            glDeleteVertexArrays(1, &m_id);
        }
    }

    VertexArray::VertexArray(VertexArray&& other) noexcept
        : m_id(other.m_id)
    {
        other.m_id = 0;
    }

    VertexArray& VertexArray::operator=(VertexArray&& other) noexcept
    {
        if (this != &other)
        {
            if (m_id != 0)
            {
                glDeleteVertexArrays(1, &m_id);
            }

            m_id = other.m_id;
            other.m_id = 0;
        }

        return *this;
    }

    void VertexArray::Bind() const
    {
        glBindVertexArray(m_id);
    }

    void VertexArray::Unbind()
    {
        glBindVertexArray(0);
    }

    GLuint VertexArray::GetId() const
    {
        return m_id;
    }
}