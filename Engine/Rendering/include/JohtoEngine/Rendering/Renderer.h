#pragma once

namespace JohtoEngine::Rendering
{
    class Renderer
    {
        public:
            static void SetViewport(int x, int y, int width, int height);
            static void SetClearColor(float red, float green, float blue, float alpha);
            static void Clear();
    };
}