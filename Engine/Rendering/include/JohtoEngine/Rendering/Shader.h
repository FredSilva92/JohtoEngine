#pragma once

#include <string>
#include <glad/glad.h>

namespace JohtoEngine::Rendering {
    class Shader
    {
        public:
            Shader();
            ~Shader();

            bool Load(const std::string& vertexPath, const std::string& fragmentPath);
            void Use() const;
            void Validate() const;

        private:

            void CreateProgram(const std::string& vertexPath, const std::string& fragmentPath);
            void Compile(const std::string& vertexSource, const std::string& fragmentSource);
            GLuint m_id;
    };
}