#include "Mesh.h"

#include <cmath>
#include <iostream>
#include <glm/gtc/constants.hpp>

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned>& indices)
    : indexCount_(static_cast<GLsizei>(indices.size())) {
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(),
                 GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned), indices.data(),
                 GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));

    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteBuffers(1, &ebo_);
    glDeleteBuffers(1, &vbo_);
    glDeleteVertexArrays(1, &vao_);
}

void Mesh::draw() const {
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}

std::unique_ptr<Mesh> Mesh::sphere(int stacks, int slices) {
    std::vector<Vertex> v;
    std::vector<unsigned> idx;
    const float pi = glm::pi<float>();

    for (int i = 0; i <= stacks; ++i) {
        const float phi = pi * i / stacks;              // 0..pi (від північного полюса)
        for (int j = 0; j <= slices; ++j) {
            const float theta = 2.0f * pi * j / slices; // 0..2pi
            glm::vec3 n{std::sin(phi) * std::cos(theta), std::cos(phi),
                        std::sin(phi) * std::sin(theta)};
            v.push_back({n, n, {1.0f - float(j) / slices, 1.0f - float(i) / stacks}});
        }
    }
    for (int i = 0; i < stacks; ++i)
        for (int j = 0; j < slices; ++j) {
            const unsigned a = i * (slices + 1) + j, b = a + slices + 1;
            idx.insert(idx.end(), {a, a + 1, b, b, a + 1, b + 1});
        }
    return std::make_unique<Mesh>(v, idx);
}

std::unique_ptr<Mesh> Mesh::cube() {
    std::vector<Vertex> v;
    std::vector<unsigned> idx;
    const glm::vec3 normals[6] = {{0, 0, 1}, {0, 0, -1}, {1, 0, 0},
                                  {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}};
    for (const auto& n : normals) {
        const glm::vec3 u = std::abs(n.y) > 0.5f ? glm::vec3(1, 0, 0) : glm::vec3(0, 1, 0);
        const glm::vec3 s = glm::cross(u, n);   // друга вісь грані (обхід проти год. стрілки)
        const auto base = static_cast<unsigned>(v.size());
        v.push_back({(n - s - u) * 0.5f, n, {0, 0}});
        v.push_back({(n + s - u) * 0.5f, n, {1, 0}});
        v.push_back({(n + s + u) * 0.5f, n, {1, 1}});
        v.push_back({(n - s + u) * 0.5f, n, {0, 1}});
        idx.insert(idx.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
    }
    return std::make_unique<Mesh>(v, idx);
}

std::unique_ptr<Mesh> Mesh::loadObj(const std::string& path) {
    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(path)) {
        std::cerr << "Cannot load model " << path << ": " << reader.Error() << "\n";
        return nullptr;
    }
    const auto& attrib = reader.GetAttrib();
    std::vector<Vertex> v;
    std::vector<unsigned> idx;

    for (const auto& shape : reader.GetShapes())
        for (const auto& i : shape.mesh.indices) {
            Vertex vert{};
            vert.position = {attrib.vertices[3 * i.vertex_index + 0],
                             attrib.vertices[3 * i.vertex_index + 1],
                             attrib.vertices[3 * i.vertex_index + 2]};
            if (i.normal_index >= 0)
                vert.normal = {attrib.normals[3 * i.normal_index + 0],
                               attrib.normals[3 * i.normal_index + 1],
                               attrib.normals[3 * i.normal_index + 2]};
            if (i.texcoord_index >= 0)
                vert.uv = {attrib.texcoords[2 * i.texcoord_index + 0],
                           attrib.texcoords[2 * i.texcoord_index + 1]};
            idx.push_back(static_cast<unsigned>(v.size()));
            v.push_back(vert);
        }
    return std::make_unique<Mesh>(v, idx);
}
