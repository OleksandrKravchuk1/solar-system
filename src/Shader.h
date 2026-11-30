#pragma once

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

// Шейдерна програма: vertex + fragment (+ необов'язковий geometry)
class Shader {
public:
    Shader(const std::string& vertPath, const std::string& fragPath,
           const std::string& geomPath = "");
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;
    GLuint id() const { return program_; }

    void setInt(const std::string& name, int v) const;
    void setFloat(const std::string& name, float v) const;
    void setBool(const std::string& name, bool v) const;
    void setVec3(const std::string& name, const glm::vec3& v) const;
    void setMat3(const std::string& name, const glm::mat3& m) const;
    void setMat4(const std::string& name, const glm::mat4& m) const;

private:
    GLuint program_ = 0;
    GLint loc(const std::string& name) const;
};
