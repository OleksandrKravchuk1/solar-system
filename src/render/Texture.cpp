#include "render/Texture.h"

#include <iostream>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace
{

  GLenum formatFor(int channels)
  {
    if (channels == 4)
      return GL_RGBA;
    if (channels == 1)
      return GL_RED;
    return GL_RGB;
  }

  void upload(int w, int h, GLenum format, const unsigned char *data)
  {
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), w, h, 0, format, GL_UNSIGNED_BYTE, data);
  }

  std::vector<unsigned char> missingTexturePixels(int size, int cell)
  {
    std::vector<unsigned char> pixels(size * size * 3);
    for (int y = 0; y < size; ++y)
      for (int x = 0; x < size; ++x)
      {
        const bool magenta = ((x / cell + y / cell) % 2) != 0;
        const int i = (y * size + x) * 3;
        pixels[i + 0] = magenta ? 255 : 0;
        pixels[i + 1] = 0;
        pixels[i + 2] = magenta ? 255 : 0;
      }
    return pixels;
  }

}

void Texture::create()
{
  glGenTextures(1, &id_);
  glBindTexture(GL_TEXTURE_2D, id_);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

Texture::Texture(const std::string &path)
{
  create();

  stbi_set_flip_vertically_on_load(true);
  int w = 0, h = 0, channels = 0;
  unsigned char *data = stbi_load(path.c_str(), &w, &h, &channels, 0);

  if (data)
  {
    upload(w, h, formatFor(channels), data);
    stbi_image_free(data);
  }
  else
  {
    std::cerr << "Texture not found: " << path << "\n";
    const int size = 64;
    upload(size, size, GL_RGB, missingTexturePixels(size, 8).data());
  }
  glGenerateMipmap(GL_TEXTURE_2D);
}

Texture::Texture(glm::vec3 solidColor)
{
  create();
  const unsigned char pixel[3] = {static_cast<unsigned char>(solidColor.r * 255),
                                  static_cast<unsigned char>(solidColor.g * 255),
                                  static_cast<unsigned char>(solidColor.b * 255)};
  upload(1, 1, GL_RGB, pixel);
  glGenerateMipmap(GL_TEXTURE_2D);
}

Texture::~Texture()
{
  glDeleteTextures(1, &id_);
}

void Texture::bind(int unit) const
{
  glActiveTexture(GL_TEXTURE0 + unit);
  glBindTexture(GL_TEXTURE_2D, id_);
}
