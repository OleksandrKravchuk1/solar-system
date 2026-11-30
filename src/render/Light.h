#pragma once

#include <vector>
#include <glm/glm.hpp>

#include "render/Shader.h"

struct PointLight
{
  glm::vec3 position;
  glm::vec3 color;
  float intensity;
  float linear;
  float quadratic;
};

void uploadLights(const Shader &s, const std::vector<PointLight> &lights);
