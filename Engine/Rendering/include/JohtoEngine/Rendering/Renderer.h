#pragma once

#include <glad/glad.h>

namespace JohtoEngine::Rendering
{
    class Shader;
    class VertexArray;
    class IndexBuffer;

    class Renderer
    {
        public:
            void setViewport(int x, int y, int width, int height);
            void setClearColor(float red, float green, float blue, float alpha);
            void clear();

            void Draw(const VertexArray& vertexArray,
                      const Shader& shader,
                      GLsizei vertexCount);

            void DrawIndexed(const VertexArray& vertexArray,
                             const IndexBuffer& indexBuffer,
                             const Shader& shader,
                             GLenum primitive = GL_TRIANGLES);
    };
}