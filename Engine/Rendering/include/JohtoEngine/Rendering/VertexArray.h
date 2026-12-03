#pragma once

#include <cstddef>

#include <glad/glad.h>

namespace JohtoEngine::Rendering
{
    class VertexArray
    {
        public:
            VertexArray();
            ~VertexArray();

            VertexArray(const VertexArray&) = delete;
            VertexArray& operator=(const VertexArray&) = delete;

            VertexArray(VertexArray&& other) noexcept;
            VertexArray& operator=(VertexArray&& other) noexcept;

            void Bind() const;
            static void Unbind();

            void SetAttributePointer(
                GLuint index,
                GLint size,
                GLenum type,
                GLsizei stride,
                std::size_t offset) const;

            GLuint GetId() const;

        private:
            mutable GLuint m_id;
    };
}