#pragma once

namespace JohtoEngine::Rendering
{
    class Renderer
    {
        public:
            void setViewport(int x, int y, int width, int height);
            void setClearColor(float red, float green, float blue, float alpha);
            void clear();
    };
}