#pragma once

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

class Texture
{
public:
  explicit Texture(const std::string &path);
  explicit Texture(glm::vec3 solidColor);
  ~Texture();

  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;

  void bind(int unit = 0) const;
  GLuint id() const
  {
    return id_;
  }

private:
  void create();

  GLuint id_ = 0;
};
