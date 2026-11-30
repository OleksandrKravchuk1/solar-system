#pragma once

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

// 2D-текстура OpenGL
class Texture {
public:
    // Завантажує файл (png/jpg). Якщо файлу немає, створює шахову текстуру-заглушку
    // кольорів a/b, щоб програма не падала, поки текстур ще немає.
    explicit Texture(const std::string& path,
                     glm::vec3 fallbackA = {1, 1, 1}, glm::vec3 fallbackB = {0.6f, 0.6f, 0.6f});
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(int unit = 0) const;
    GLuint id() const { return id_; }

private:
    GLuint id_ = 0;
};
