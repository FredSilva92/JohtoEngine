#pragma once

#include <glad/glad.h>

namespace JohtoEngine::Rendering
{
    class Shader;
    class VertexArray;

    class Renderer
    {
        public:
            void setViewport(int x, int y, int width, int height);
            void setClearColor(float red, float green, float blue, float alpha);
            void clear();

            void Draw(const VertexArray& vertexArray,
                      const Shader& shader,
                      GLsizei vertexCount);
    };
}