#include "JohtoEngine/Rendering/Renderer.h"

#include <glad/glad.h>

#include "JohtoEngine/Rendering/IndexBuffer.h"
#include "JohtoEngine/Rendering/Shader.h"
#include "JohtoEngine/Rendering/VertexArray.h"

namespace JohtoEngine::Rendering
{
    void Renderer::setViewport(int x, int y, int width, int height)
    {
        glViewport(x, y, width, height);
    }

    void Renderer::setClearColor(float red, float green, float blue, float alpha)
    {
        glClearColor(red, green, blue, alpha);
    }

    void Renderer::clear()
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::Draw(const VertexArray& vertexArray,
                        const Shader& shader,
                        GLsizei vertexCount)
    {
        shader.Use();
        vertexArray.Bind();
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
        VertexArray::Unbind();
    }

    void Renderer::DrawIndexed(const VertexArray& vertexArray,
                               const IndexBuffer& indexBuffer,
                               const Shader& shader,
                               GLenum primitive)
    {
        shader.Use();
        vertexArray.Bind();
        indexBuffer.Bind();
        glDrawElements(primitive, indexBuffer.GetCount(), GL_UNSIGNED_INT, nullptr);
        IndexBuffer::Unbind();
        VertexArray::Unbind();
    }
}