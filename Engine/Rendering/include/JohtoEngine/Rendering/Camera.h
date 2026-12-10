#pragma once

#include <glm/glm.hpp>

namespace JohtoEngine::Rendering {
    class Camera
    {
        public:
            Camera();
            Camera(float fieldOfViewRadians,
                   float aspectRatio,
                   float nearClip,
                   float farClip);

            void SetPosition(const glm::vec3& position);
            void SetRotation(const glm::vec3& rotationRadians);
            void SetFieldOfView(float fieldOfViewRadians);
            void SetAspectRatio(float aspectRatio);
            void SetClipPlanes(float nearClip, float farClip);

            glm::mat4 GetViewMatrix() const;
            glm::mat4 GetProjectionMatrix() const;

        private:
            glm::vec3 m_position;
            glm::vec3 m_rotation;
            float m_fieldOfView;
            float m_aspectRatio;
            float m_nearClip;
            float m_farClip;
    };
}
