#pragma once

#include <memory>
#include <string>
#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

// Геометрія на GPU: VAO + VBO + EBO
class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned>& indices);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;

    // Процедурні примітиви
    static std::unique_ptr<Mesh> sphere(int stacks = 48, int slices = 48);
    static std::unique_ptr<Mesh> cube();

    // Модель з файлу .obj (через tinyobjloader); nullptr, якщо не вдалося
    static std::unique_ptr<Mesh> loadObj(const std::string& path);

private:
    GLuint vao_ = 0, vbo_ = 0, ebo_ = 0;
    GLsizei indexCount_ = 0;
};
