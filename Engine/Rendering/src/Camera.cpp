#include "JohtoEngine/Rendering/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace JohtoEngine::Rendering {
    Camera::Camera()
        : m_position(0.0f, 0.0f, 3.0f),
          m_rotation(0.0f, 0.0f, 0.0f),
          m_fieldOfView(45.0f * 3.14159265359f / 180.0f),
          m_aspectRatio(1280.0f / 720.0f),
          m_nearClip(0.1f),
          m_farClip(100.0f)
    {
    }

    Camera::Camera(float fieldOfViewRadians,
                   float aspectRatio,
                   float nearClip,
                   float farClip)
        : m_position(0.0f, 0.0f, 0.0f),
          m_rotation(0.0f, 0.0f, 0.0f),
          m_fieldOfView(fieldOfViewRadians),
          m_aspectRatio(aspectRatio),
          m_nearClip(nearClip),
          m_farClip(farClip)
    {
    }

    void Camera::SetPosition(const glm::vec3& position)
    {
        m_position = position;
    }

    void Camera::SetRotation(const glm::vec3& rotationRadians)
    {
        m_rotation = rotationRadians;
    }

    void Camera::SetFieldOfView(float fieldOfViewRadians)
    {
        m_fieldOfView = fieldOfViewRadians;
    }

    void Camera::SetAspectRatio(float aspectRatio)
    {
        m_aspectRatio = aspectRatio;
    }

    void Camera::SetClipPlanes(float nearClip, float farClip)
    {
        m_nearClip = nearClip;
        m_farClip = farClip;
    }

    glm::mat4 Camera::GetViewMatrix() const
    {
        const glm::vec3 target = m_position + glm::vec3(0.0f, 0.0f, -1.0f);
        return glm::lookAt(m_position, target, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    glm::mat4 Camera::GetProjectionMatrix() const
    {
        return glm::perspective(m_fieldOfView, m_aspectRatio, m_nearClip, m_farClip);
    }
}
