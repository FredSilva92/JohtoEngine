#pragma once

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

            GLuint GetId() const;

        private:
            GLuint m_id;
    };
}