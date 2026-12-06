#pragma once

#include <string>
#include <unordered_map>

#include <glad/glad.h>
#include <glm/glm.hpp>

namespace JohtoEngine::Rendering {
    class Shader
    {
        public:
            Shader();
            ~Shader();

            Shader(const Shader&) = delete;
            Shader& operator=(const Shader&) = delete;

            Shader(Shader&& other) noexcept;
            Shader& operator=(Shader&& other) noexcept;

            bool Load(const std::string& vertexPath, const std::string& fragmentPath);
            void Use() const;
            void Validate();

            void SetUniform(const std::string& name, int value);
            void SetUniform(const std::string& name, float value);
            void SetUniform(const std::string& name, const glm::vec2& value);
            void SetUniform(const std::string& name, const glm::vec3& value);
            void SetUniform(const std::string& name, const glm::vec4& value);
            void SetUniform(const std::string& name, const glm::mat4& value);

            GLuint GetId() const;
            const std::string& GetLastError() const;

        private:
            void SetUniformInt(const std::string& name, int value);
            void SetUniformFloat(const std::string& name, float value);
            void SetUniformVec2(const std::string& name, const glm::vec2& value);
            void SetUniformVec3(const std::string& name, const glm::vec3& value);
            void SetUniformVec4(const std::string& name, const glm::vec4& value);
            void SetUniformMat4(const std::string& name, const glm::mat4& value);

            GLint GetUniformLocation(const std::string& name);
            void ClearUniformCache();

            void CreateProgram(const std::string& vertexPath, const std::string& fragmentPath);
            void Compile(const std::string& vertexSource, const std::string& fragmentSource);

            GLuint m_id;
            std::unordered_map<std::string, GLint> m_uniformLocations;
            std::string m_lastError;
    };
}