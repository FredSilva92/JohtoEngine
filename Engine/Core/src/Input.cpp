#include "JohtoEngine/Core/Input.h"

namespace JohtoEngine::Core
{
    void Input::BeginFrame()
    {
        for (int index = 0; index < 5; ++index)
        {
            m_previousState[index] = m_currentState[index];
        }
    }

    void Input::SetKeyState(Key key, bool pressed)
    {
        m_currentState[GetKeyIndex(key)] = pressed;
    }

    bool Input::IsKeyPressed(Key key) const
    {
        const int index = GetKeyIndex(key);
        return m_currentState[index] && !m_previousState[index];
    }

    bool Input::IsKeyDown(Key key) const
    {
        return m_currentState[GetKeyIndex(key)];
    }

    int Input::GetKeyIndex(Key key)
    {
        return static_cast<int>(key);
    }
}
