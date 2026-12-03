#include "JohtoEngine/Rendering/IndexBuffer.h"

namespace JohtoEngine::Rendering
{
    IndexBuffer::IndexBuffer()
        : m_id(0),
          m_count(0)
    {
    }

    IndexBuffer::IndexBuffer(const void* data, std::size_t size, GLsizei count, GLenum usage)
        : IndexBuffer()
    {
        SetData(data, size, count, usage);
    }

    IndexBuffer::~IndexBuffer()
    {
        if (m_id != 0)
        {
            glDeleteBuffers(1, &m_id);
        }
    }

    IndexBuffer::IndexBuffer(IndexBuffer&& other) noexcept
        : m_id(other.m_id),
          m_count(other.m_count)
    {
        other.m_id = 0;
        other.m_count = 0;
    }

    IndexBuffer& IndexBuffer::operator=(IndexBuffer&& other) noexcept
    {
        if (this != &other)
        {
            if (m_id != 0)
            {
                glDeleteBuffers(1, &m_id);
            }

            m_id = other.m_id;
            m_count = other.m_count;
            other.m_id = 0;
            other.m_count = 0;
        }

        return *this;
    }

    void IndexBuffer::Bind() const
    {
        if (m_id == 0)
        {
            glGenBuffers(1, &m_id);
        }

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
    }

    void IndexBuffer::Unbind()
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    void IndexBuffer::SetData(const void* data, std::size_t size, GLsizei count, GLenum usage)
    {
        m_count = count;
        Bind();
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(size), data, usage);
    }

    GLsizei IndexBuffer::GetCount() const
    {
        return m_count;
    }

    GLuint IndexBuffer::GetId() const
    {
        return m_id;
    }
}