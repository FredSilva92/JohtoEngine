#pragma once

namespace JohtoEngine::Core
{
    class Time
    {
    public:
        void BeginFrame();

        float GetDeltaSeconds() const;

    private:
        unsigned long long m_previousTick = 0;
        float m_deltaSeconds = 0.0f;
    };
}
