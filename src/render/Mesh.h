#pragma once

#include <memory>
#include <string>
#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>

struct Vertex
{
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec2 uv;
  glm::vec3 color{1.0f, 1.0f, 1.0f};
};

class Mesh
{
public:
  Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned> &indices);
  ~Mesh();

  Mesh(const Mesh &) = delete;
  Mesh &operator=(const Mesh &) = delete;

  void draw() const;

  static std::unique_ptr<Mesh> sphere(int stacks = 48, int slices = 48);
  static std::unique_ptr<Mesh> cube();

  static std::unique_ptr<Mesh> loadObj(const std::string &path);

  std::string texturePath;

private:
  GLuint vao_ = 0, vbo_ = 0, ebo_ = 0;
  GLsizei indexCount_ = 0;
};
