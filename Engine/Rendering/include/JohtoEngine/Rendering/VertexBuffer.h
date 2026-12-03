#pragma once

#include <cstddef>

#include <glad/glad.h>

namespace JohtoEngine::Rendering
{
    class VertexBuffer
    {
        public:
            VertexBuffer();
            VertexBuffer(const void* data, std::size_t size, GLenum usage = GL_STATIC_DRAW);
            ~VertexBuffer();

            VertexBuffer(const VertexBuffer&) = delete;
            VertexBuffer& operator=(const VertexBuffer&) = delete;

            VertexBuffer(VertexBuffer&& other) noexcept;
            VertexBuffer& operator=(VertexBuffer&& other) noexcept;

            void Bind() const;
            static void Unbind();

            void SetData(const void* data, std::size_t size, GLenum usage = GL_STATIC_DRAW);

            GLuint GetId() const;

        private:
            mutable GLuint m_id;
    };
}