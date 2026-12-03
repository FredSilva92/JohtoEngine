#include "JohtoEngine/Core/Time.h"

#include <SDL.h>

namespace JohtoEngine::Core
{
    void Time::BeginFrame()
    {
        const unsigned long long currentTick = SDL_GetTicks64();

        if (m_previousTick == 0)
        {
            m_previousTick = currentTick;
            m_deltaSeconds = 0.0f;
            return;
        }

        m_deltaSeconds =
            static_cast<float>(currentTick - m_previousTick) / 1000.0f;
        m_previousTick = currentTick;
    }

    float Time::GetDeltaSeconds() const
    {
        return m_deltaSeconds;
    }
}
