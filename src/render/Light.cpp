#include "render/Light.h"

#include <string>

void uploadLights(const Shader &s, const std::vector<PointLight> &lights)
{
  s.setInt("uLightCount", static_cast<int>(lights.size()));
  for (size_t i = 0; i < lights.size(); ++i)
  {
    const std::string p = "uLights[" + std::to_string(i) + "].";
    s.setVec3(p + "position", lights[i].position);
    s.setVec3(p + "color", lights[i].color);
    s.setFloat(p + "intensity", lights[i].intensity);
    s.setFloat(p + "linear", lights[i].linear);
    s.setFloat(p + "quadratic", lights[i].quadratic);
  }
}
