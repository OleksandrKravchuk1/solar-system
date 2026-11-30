#include "render/Mesh.h"

#include <cmath>
#include <algorithm>
#include <iostream>
#include <glm/gtc/constants.hpp>

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

Mesh::Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned> &indices)
    : indexCount_(static_cast<GLsizei>(indices.size()))
{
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
                        (void *)offsetof(Vertex, position));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, normal));
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, uv));
  glEnableVertexAttribArray(3);
  glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, color));

  glBindVertexArray(0);
}

Mesh::~Mesh()
{
  glDeleteBuffers(1, &ebo_);
  glDeleteBuffers(1, &vbo_);
  glDeleteVertexArrays(1, &vao_);
}

void Mesh::draw() const
{
  glBindVertexArray(vao_);
  glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}

std::unique_ptr<Mesh> Mesh::sphere(int stacks, int slices)
{
  std::vector<Vertex> v;
  std::vector<unsigned> idx;
  const float pi = glm::pi<float>();

  for (int i = 0; i <= stacks; ++i)
  {
    const float phi = pi * i / stacks;
    for (int j = 0; j <= slices; ++j)
    {
      const float theta = 2.0f * pi * j / slices;
      glm::vec3 n{std::sin(phi) * std::cos(theta), std::cos(phi),
                  std::sin(phi) * std::sin(theta)};
      v.push_back({n, n, {1.0f - float(j) / slices, 1.0f - float(i) / stacks}});
    }
  }
  for (int i = 0; i < stacks; ++i)
    for (int j = 0; j < slices; ++j)
    {
      const unsigned a = i * (slices + 1) + j, b = a + slices + 1;
      idx.insert(idx.end(), {a, a + 1, b, b, a + 1, b + 1});
    }
  return std::make_unique<Mesh>(v, idx);
}

std::unique_ptr<Mesh> Mesh::cube()
{
  std::vector<Vertex> v;
  std::vector<unsigned> idx;
  const glm::vec3 normals[6] = {{0, 0, 1}, {0, 0, -1}, {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}};
  for (const auto &n : normals)
  {
    const glm::vec3 u = std::abs(n.y) > 0.5f ? glm::vec3(1, 0, 0) : glm::vec3(0, 1, 0);
    const glm::vec3 s = glm::cross(u, n);
    const auto base = static_cast<unsigned>(v.size());
    v.push_back({(n - s - u) * 0.5f, n, {0, 0}});
    v.push_back({(n + s - u) * 0.5f, n, {1, 0}});
    v.push_back({(n + s + u) * 0.5f, n, {1, 1}});
    v.push_back({(n - s + u) * 0.5f, n, {0, 1}});
    idx.insert(idx.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
  }
  return std::make_unique<Mesh>(v, idx);
}

std::unique_ptr<Mesh> Mesh::loadObj(const std::string &path)
{
  tinyobj::ObjReader reader;
  if (!reader.ParseFromFile(path))
  {
    std::cerr << "Cannot load model " << path << ": " << reader.Error() << "\n";
    return nullptr;
  }
  const auto &attrib = reader.GetAttrib();
  const auto &materials = reader.GetMaterials();
  std::vector<Vertex> v;
  std::vector<unsigned> idx;
  std::vector<char> generated;

  std::vector<glm::vec3> smooth(attrib.vertices.size() / 3, glm::vec3(0.0f));
  for (const auto &shape : reader.GetShapes())
    for (size_t k = 0; k + 2 < shape.mesh.indices.size(); k += 3)
    {
      glm::vec3 p[3];
      for (int c = 0; c < 3; ++c)
      {
        const int vi = shape.mesh.indices[k + c].vertex_index;
        p[c] = {attrib.vertices[3 * vi + 0], attrib.vertices[3 * vi + 1], attrib.vertices[3 * vi + 2]};
      }
      const glm::vec3 faceNormal = glm::cross(p[1] - p[0], p[2] - p[0]);
      for (int c = 0; c < 3; ++c)
        smooth[shape.mesh.indices[k + c].vertex_index] += faceNormal;
    }

  for (const auto &shape : reader.GetShapes())
    for (size_t k = 0; k < shape.mesh.indices.size(); ++k)
    {
      const auto &i = shape.mesh.indices[k];
      Vertex vert{};
      vert.position = {attrib.vertices[3 * i.vertex_index + 0],
                       attrib.vertices[3 * i.vertex_index + 1],
                       attrib.vertices[3 * i.vertex_index + 2]};
      bool generatedNormal = false;
      if (i.normal_index >= 0)
        vert.normal = {attrib.normals[3 * i.normal_index + 0],
                       attrib.normals[3 * i.normal_index + 1],
                       attrib.normals[3 * i.normal_index + 2]};
      else if (glm::length(smooth[i.vertex_index]) > 0.0f)
      {
        vert.normal = glm::normalize(smooth[i.vertex_index]);
        generatedNormal = true;
      }
      if (i.texcoord_index >= 0)
        vert.uv = {attrib.texcoords[2 * i.texcoord_index + 0],
                   attrib.texcoords[2 * i.texcoord_index + 1]};

      const int mat = shape.mesh.material_ids[k / 3];
      if (mat >= 0 && mat < static_cast<int>(materials.size()) &&
          materials[mat].diffuse_texname.empty())
        vert.color = {materials[mat].diffuse[0], materials[mat].diffuse[1],
                      materials[mat].diffuse[2]};

      idx.push_back(static_cast<unsigned>(v.size()));
      v.push_back(vert);
      generated.push_back(generatedNormal);
    }

  glm::vec3 lo(1e30f), hi(-1e30f);
  for (const Vertex &vert : v)
  {
    lo = glm::min(lo, vert.position);
    hi = glm::max(hi, vert.position);
  }
  const glm::vec3 center = (lo + hi) * 0.5f;
  const glm::vec3 size = hi - lo;
  const float radius = std::max(size.x, std::max(size.y, size.z)) * 0.5f;
  for (size_t n = 0; n < v.size(); ++n)
  {
    v[n].position = (v[n].position - center) / radius;
    if (generated[n] && glm::dot(v[n].normal, v[n].position) < 0.0f)
      v[n].normal = -v[n].normal;
  }

  auto mesh = std::make_unique<Mesh>(v, idx);
  const size_t slash = path.find_last_of("/\\");
  const std::string dir = slash == std::string::npos ? "" : path.substr(0, slash + 1);
  for (const auto &m : materials)
    if (!m.diffuse_texname.empty())
    {
      mesh->texturePath = dir + m.diffuse_texname;
      break;
    }
  return mesh;
}
