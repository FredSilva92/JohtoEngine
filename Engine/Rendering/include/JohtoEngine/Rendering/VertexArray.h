#pragma once

#include <cstddef>

#include <glad/glad.h>

namespace JohtoEngine::Rendering
{
    struct VertexAttribute
    {
        GLuint Index;
        GLint Size;
        GLenum Type;
        GLsizei Stride;
        std::size_t Offset;
        GLboolean Normalized;
    };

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

            void EnableAttribute(GLuint index) const;
            void DisableAttribute(GLuint index) const;

            void SetAttributePointer(
                GLuint index,
                GLint size,
                GLenum type,
                GLsizei stride,
                std::size_t offset) const;

            void SetAttribute(const VertexAttribute& attribute) const;

            GLuint GetId() const;

        private:
            mutable GLuint m_id;
    };
}