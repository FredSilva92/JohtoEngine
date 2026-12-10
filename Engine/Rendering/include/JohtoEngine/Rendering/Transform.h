#pragma once

#include <glm/glm.hpp>

namespace JohtoEngine::Rendering {
    class Transform
    {
        public:
            Transform();

            void SetPosition(const glm::vec3& position);
            void SetRotation(const glm::vec3& rotationRadians);
            void SetScale(const glm::vec3& scale);

            void Translate(const glm::vec3& delta);
            void Rotate(const glm::vec3& deltaRadians);

            const glm::vec3& GetPosition() const;
            const glm::vec3& GetRotation() const;
            const glm::vec3& GetScale() const;

            glm::mat4 GetModelMatrix() const;

        private:
            glm::vec3 m_position;
            glm::vec3 m_rotation;
            glm::vec3 m_scale;
    };
}
