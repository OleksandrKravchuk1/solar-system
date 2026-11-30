#include "Shader.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <glm/gtc/type_ptr.hpp>

namespace {

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open shader file: " + path);
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint compile(GLenum type, const std::string& path) {
    const std::string src = readFile(path);
    const char* c = src.c_str();
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &c, nullptr);
    glCompileShader(s);

    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        throw std::runtime_error("Shader compile error in " + path + ":\n" + log);
    }
    return s;
}

} // namespace

Shader::Shader(const std::string& vertPath, const std::string& fragPath,
               const std::string& geomPath) {
    GLuint vs = compile(GL_VERTEX_SHADER, vertPath);
    GLuint fs = compile(GL_FRAGMENT_SHADER, fragPath);
    GLuint gs = geomPath.empty() ? 0 : compile(GL_GEOMETRY_SHADER, geomPath);

    program_ = glCreateProgram();
    glAttachShader(program_, vs);
    glAttachShader(program_, fs);
    if (gs) glAttachShader(program_, gs);
    glLinkProgram(program_);

    GLint ok = 0;
    glGetProgramiv(program_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(program_, sizeof(log), nullptr, log);
        throw std::runtime_error(std::string("Shader link error:\n") + log);
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    if (gs) glDeleteShader(gs);
}

Shader::~Shader() { glDeleteProgram(program_); }

void Shader::use() const { glUseProgram(program_); }

GLint Shader::loc(const std::string& name) const {
    return glGetUniformLocation(program_, name.c_str());
}

void Shader::setInt(const std::string& n, int v) const { glUniform1i(loc(n), v); }
void Shader::setFloat(const std::string& n, float v) const { glUniform1f(loc(n), v); }
void Shader::setBool(const std::string& n, bool v) const { glUniform1i(loc(n), v ? 1 : 0); }
void Shader::setVec3(const std::string& n, const glm::vec3& v) const {
    glUniform3fv(loc(n), 1, glm::value_ptr(v));
}
void Shader::setMat3(const std::string& n, const glm::mat3& m) const {
    glUniformMatrix3fv(loc(n), 1, GL_FALSE, glm::value_ptr(m));
}
void Shader::setMat4(const std::string& n, const glm::mat4& m) const {
    glUniformMatrix4fv(loc(n), 1, GL_FALSE, glm::value_ptr(m));
}
