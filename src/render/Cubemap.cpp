#include "render/Cubemap.h"

#include <iostream>
#include <stb_image.h>

Cubemap::Cubemap(const std::vector<std::string> &faces)
{
  glGenTextures(1, &id_);
  glBindTexture(GL_TEXTURE_CUBE_MAP, id_);

  stbi_set_flip_vertically_on_load(false);

  for (size_t i = 0; i < faces.size(); ++i)
  {
    int w = 0, h = 0, channels = 0;
    unsigned char *data = stbi_load(faces[i].c_str(), &w, &h, &channels, 3);
    if (!data)
    {
      std::cerr << "Cubemap face not found: " << faces[i] << "\n";
      continue;
    }
    glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + static_cast<GLenum>(i), 0, GL_RGB,
                 w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);
  }

  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

  stbi_set_flip_vertically_on_load(true);
}

Cubemap::~Cubemap()
{
  glDeleteTextures(1, &id_);
}

void Cubemap::bind(int unit) const
{
  glActiveTexture(GL_TEXTURE0 + unit);
  glBindTexture(GL_TEXTURE_CUBE_MAP, id_);
}