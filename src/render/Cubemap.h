#pragma once

#include <string>
#include <vector>
#include <glad/glad.h>

class Cubemap
{
public:
  explicit Cubemap(const std::vector<std::string> &faces);
  ~Cubemap();

  Cubemap(const Cubemap &) = delete;
  Cubemap &operator=(const Cubemap &) = delete;

  void bind(int unit = 0) const;

private:
  GLuint id_ = 0;
};