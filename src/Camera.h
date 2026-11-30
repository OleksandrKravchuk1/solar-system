#pragma once

#include <glm/glm.hpp>

// Вільна 3D-камера (FPS-стиль): WASD + миша, колесо: zoom
class Camera {
public:
    explicit Camera(glm::vec3 position = {0.0f, 3.0f, 12.0f});

    glm::mat4 view() const;
    glm::mat4 projection(float aspect) const;
    glm::vec3 position() const { return position_; }

    enum class Move { Forward, Backward, Left, Right, Up, Down };
    void move(Move dir, float dt);
    void rotate(float dx, float dy);   // зміщення миші в пікселях
    void zoom(float scrollY);

    float speed = 6.0f;
    float sensitivity = 0.1f;

private:
    void updateVectors();

    glm::vec3 position_;
    glm::vec3 front_{0.0f, 0.0f, -1.0f};
    glm::vec3 up_{0.0f, 1.0f, 0.0f};
    glm::vec3 right_{1.0f, 0.0f, 0.0f};
    const glm::vec3 worldUp_{0.0f, 1.0f, 0.0f};

    float yaw_ = -90.0f;
    float pitch_ = -12.0f;
    float fov_ = 60.0f;
};
