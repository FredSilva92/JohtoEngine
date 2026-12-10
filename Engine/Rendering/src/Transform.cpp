#include "JohtoEngine/Rendering/Transform.h"

#include <glm/gtc/matrix_transform.hpp>

namespace JohtoEngine::Rendering {
    Transform::Transform()
        : m_position(0.0f, 0.0f, 0.0f),
          m_rotation(0.0f, 0.0f, 0.0f),
          m_scale(1.0f, 1.0f, 1.0f)
    {
    }

    void Transform::SetPosition(const glm::vec3& position)
    {
        m_position = position;
    }

    void Transform::SetRotation(const glm::vec3& rotationRadians)
    {
        m_rotation = rotationRadians;
    }

    void Transform::SetScale(const glm::vec3& scale)
    {
        m_scale = scale;
    }

    void Transform::Translate(const glm::vec3& delta)
    {
        m_position += delta;
    }

    void Transform::Rotate(const glm::vec3& deltaRadians)
    {
        m_rotation += deltaRadians;
    }

    const glm::vec3& Transform::GetPosition() const
    {
        return m_position;
    }

    const glm::vec3& Transform::GetRotation() const
    {
        return m_rotation;
    }

    const glm::vec3& Transform::GetScale() const
    {
        return m_scale;
    }

    glm::mat4 Transform::GetModelMatrix() const
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, m_position);
        model = glm::rotate(model, m_rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, m_rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, m_rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, m_scale);
        return model;
    }
}
