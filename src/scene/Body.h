#pragma once

#include <memory>
#include <string>
#include <glm/glm.hpp>

#include "render/Mesh.h"
#include "render/Texture.h"

struct Body
{
  std::string name;
  std::string texture;
  float radius;
  float orbitRadius;
  float orbitSpeed;
  float spinSpeed;
  float tilt;
  float startAngle;
  int parent = -1;
  std::string model;
  bool facesParent = false;
  bool doubleSided = false;
};

struct BodyAssets
{
  std::unique_ptr<Mesh> model;
  std::unique_ptr<Texture> texture;
};

glm::mat4 bodyFrame(const Body &b, float t, const glm::mat4 &parentFrame);
glm::mat4 bodyModel(const Body &b, float t, const glm::mat4 &frame);
BodyAssets loadBodyAssets(const Body &b);
