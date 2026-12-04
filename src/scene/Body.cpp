#include "scene/Body.h"

#include <glm/gtc/matrix_transform.hpp>

#include "util/Assets.h"

glm::mat4 bodyFrame(const Body &b, float t, const glm::mat4 &parentFrame)
{
  const float angle = b.startAngle + b.orbitSpeed * t;
  glm::mat4 frame = parentFrame *
                    glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0, 1, 0)) *
                    glm::translate(glm::mat4(1.0f), glm::vec3(b.orbitRadius, 0.0f, 0.0f));
  if (!b.facesParent)
    frame = frame * glm::rotate(glm::mat4(1.0f), -angle, glm::vec3(0, 1, 0));
  return frame;
}

glm::mat4 bodyModel(const Body &b, float t, const glm::mat4 &frame)
{
  return frame * glm::rotate(glm::mat4(1.0f), glm::radians(b.tilt), glm::vec3(0, 0, 1)) *
         glm::rotate(glm::mat4(1.0f), b.spinSpeed * t, glm::vec3(0, 1, 0)) *
         glm::scale(glm::mat4(1.0f), glm::vec3(b.radius));
}

BodyAssets loadBodyAssets(const Body &b)
{
  BodyAssets assets;
  if (!b.model.empty())
  {
    assets.model = Mesh::loadObj(asset("assets/models/" + b.model));
    if (assets.model && !assets.model->texturePath.empty())
      assets.texture = std::make_unique<Texture>(assets.model->texturePath);
  }
  if (!assets.model)
    assets.texture = std::make_unique<Texture>(asset("assets/textures/" + b.texture));
  return assets;
}
