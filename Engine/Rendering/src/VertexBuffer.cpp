#include "JohtoEngine/Rendering/VertexBuffer.h"

namespace JohtoEngine::Rendering
{
    VertexBuffer::VertexBuffer()
        : m_id(0)
    {
    }

    VertexBuffer::VertexBuffer(const void* data, std::size_t size, GLenum usage)
        : VertexBuffer()
    {
        SetData(data, size, usage);
    }

    VertexBuffer::~VertexBuffer()
    {
        if (m_id != 0)
        {
            glDeleteBuffers(1, &m_id);
        }
    }

    VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept
        : m_id(other.m_id)
    {
        other.m_id = 0;
    }

    VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept
    {
        if (this != &other)
        {
            if (m_id != 0)
            {
                glDeleteBuffers(1, &m_id);
            }

            m_id = other.m_id;
            other.m_id = 0;
        }

        return *this;
    }

    void VertexBuffer::Bind() const
    {
        if (m_id == 0)
        {
            glGenBuffers(1, &m_id);
        }

        glBindBuffer(GL_ARRAY_BUFFER, m_id);
    }

    void VertexBuffer::Unbind()
    {
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    void VertexBuffer::SetData(const void* data, std::size_t size, GLenum usage)
    {
        Bind();
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(size), data, usage);
    }

    GLuint VertexBuffer::GetId() const
    {
        return m_id;
    }
}