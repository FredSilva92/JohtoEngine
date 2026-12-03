#pragma once

namespace JohtoEngine::Core
{
    enum class Key
    {
        Escape,
        A,
        D,
        W,
        S,
    };

    class Input
    {
    public:
        void BeginFrame();
        void SetKeyState(Key key, bool pressed);

        bool IsKeyPressed(Key key) const;
        bool IsKeyDown(Key key) const;

    private:
        bool m_currentState[5] = {};
        bool m_previousState[5] = {};

        static int GetKeyIndex(Key key);
    };
}
