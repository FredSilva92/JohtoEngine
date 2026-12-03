#include "JohtoEngine/Rendering/VertexArray.h"

#include <glad/glad.h>

namespace JohtoEngine::Rendering
{
    VertexArray::VertexArray()
        : m_id(0)
    {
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
        if (m_id == 0)
        {
            glGenVertexArrays(1, &m_id);
        }

        glBindVertexArray(m_id);
    }

    void VertexArray::Unbind()
    {
        glBindVertexArray(0);
    }

    void VertexArray::SetAttributePointer(
        GLuint index,
        GLint size,
        GLenum type,
        GLsizei stride,
        std::size_t offset) const
    {
        glEnableVertexAttribArray(index);
        glVertexAttribPointer(
            index,
            size,
            type,
            GL_FALSE,
            stride,
            reinterpret_cast<const void*>(offset));
    }

    GLuint VertexArray::GetId() const
    {
        return m_id;
    }
}