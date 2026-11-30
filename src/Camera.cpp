#include "Camera.h"

#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera(glm::vec3 position) : position_(position) { updateVectors(); }

glm::mat4 Camera::view() const {
    return glm::lookAt(position_, position_ + front_, up_);
}

glm::mat4 Camera::projection(float aspect) const {
    return glm::perspective(glm::radians(fov_), aspect, 0.1f, 500.0f);
}

void Camera::move(Move dir, float dt) {
    const float v = speed * dt;
    switch (dir) {
        case Move::Forward:  position_ += front_ * v; break;
        case Move::Backward: position_ -= front_ * v; break;
        case Move::Left:     position_ -= right_ * v; break;
        case Move::Right:    position_ += right_ * v; break;
        case Move::Up:       position_ += worldUp_ * v; break;
        case Move::Down:     position_ -= worldUp_ * v; break;
    }
}

void Camera::rotate(float dx, float dy) {
    yaw_ += dx * sensitivity;
    pitch_ = std::clamp(pitch_ + dy * sensitivity, -89.0f, 89.0f);
    updateVectors();
}

void Camera::zoom(float scrollY) {
    fov_ = std::clamp(fov_ - scrollY * 2.0f, 15.0f, 90.0f);
}

void Camera::updateVectors() {
    glm::vec3 f;
    f.x = std::cos(glm::radians(yaw_)) * std::cos(glm::radians(pitch_));
    f.y = std::sin(glm::radians(pitch_));
    f.z = std::sin(glm::radians(yaw_)) * std::cos(glm::radians(pitch_));
    front_ = glm::normalize(f);
    right_ = glm::normalize(glm::cross(front_, worldUp_));
    up_ = glm::normalize(glm::cross(right_, front_));
}
