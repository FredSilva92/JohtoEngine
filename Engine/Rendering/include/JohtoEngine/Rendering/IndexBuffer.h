#pragma once

#include <cstddef>

#include <glad/glad.h>

namespace JohtoEngine::Rendering
{
    class IndexBuffer
    {
        public:
            IndexBuffer();
            IndexBuffer(const void* data, std::size_t size, GLsizei count, GLenum usage = GL_STATIC_DRAW);
            ~IndexBuffer();

            IndexBuffer(const IndexBuffer&) = delete;
            IndexBuffer& operator=(const IndexBuffer&) = delete;

            IndexBuffer(IndexBuffer&& other) noexcept;
            IndexBuffer& operator=(IndexBuffer&& other) noexcept;

            void Bind() const;
            static void Unbind();

            void SetData(const void* data, std::size_t size, GLsizei count, GLenum usage = GL_STATIC_DRAW);

            GLsizei GetCount() const;
            GLuint GetId() const;

        private:
            mutable GLuint m_id;
            GLsizei m_count;
    };
}