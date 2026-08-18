#include "JohtoEngine/Rendering/Renderer.h"

#include <glad/glad.h>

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
        glClear(GL_COLOR_BUFFER_BIT);
    }
}