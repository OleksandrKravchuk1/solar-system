#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Camera.h"
#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"

namespace {

int gWidth = 1280, gHeight = 720;

struct InputState {
    Camera camera;
    bool mouseCaptured = true;
    bool firstMouse = true;
    double lastX = 0, lastY = 0;
    bool paused = false;
};

std::string asset(const std::string& rel) { return std::string(ASSET_DIR) + rel; }

struct PointLight {
    glm::vec3 position;
    glm::vec3 color;
    float intensity;
    float linear;
    float quadratic;
};

void uploadLights(const Shader& s, const std::vector<PointLight>& lights) {
    s.setInt("uLightCount", static_cast<int>(lights.size()));
    for (size_t i = 0; i < lights.size(); ++i) {
        const std::string p = "uLights[" + std::to_string(i) + "].";
        s.setVec3(p + "position", lights[i].position);
        s.setVec3(p + "color", lights[i].color);
        s.setFloat(p + "intensity", lights[i].intensity);
        s.setFloat(p + "linear", lights[i].linear);
        s.setFloat(p + "quadratic", lights[i].quadratic);
    }
}

void drawMesh(const Shader& s, const Mesh& mesh, const glm::mat4& model) {
    s.setMat4("uModel", model);
    s.setMat3("uNormalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
    mesh.draw();
}

void processKeyboard(GLFWwindow* w, Camera& cam, float dt) {
    cam.speed = glfwGetKey(w, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ? 18.0f : 6.0f;
    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) cam.move(Camera::Move::Forward, dt);
    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) cam.move(Camera::Move::Backward, dt);
    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) cam.move(Camera::Move::Left, dt);
    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) cam.move(Camera::Move::Right, dt);
    if (glfwGetKey(w, GLFW_KEY_SPACE) == GLFW_PRESS) cam.move(Camera::Move::Up, dt);
    if (glfwGetKey(w, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) cam.move(Camera::Move::Down, dt);
}

} // namespace

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);   // MSAA

    GLFWwindow* window = glfwCreateWindow(gWidth, gHeight, "Lab 3: Solar system", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to load OpenGL via GLAD\n";
        return 1;
    }
    std::cout << "OpenGL " << glGetString(GL_VERSION) << " | " << glGetString(GL_RENDERER) << "\n";

    InputState input;
    glfwSetWindowUserPointer(window, &input);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwSetFramebufferSizeCallback(window, [](GLFWwindow*, int w, int h) {
        gWidth = w;
        gHeight = h;
        glViewport(0, 0, w, h);
    });
    glfwSetCursorPosCallback(window, [](GLFWwindow* w, double x, double y) {
        auto* in = static_cast<InputState*>(glfwGetWindowUserPointer(w));
        if (!in->mouseCaptured) return;
        if (in->firstMouse) {
            in->lastX = x;
            in->lastY = y;
            in->firstMouse = false;
        }
        in->camera.rotate(float(x - in->lastX), float(in->lastY - y));
        in->lastX = x;
        in->lastY = y;
    });
    glfwSetScrollCallback(window, [](GLFWwindow* w, double, double dy) {
        static_cast<InputState*>(glfwGetWindowUserPointer(w))->camera.zoom(float(dy));
    });
    glfwSetKeyCallback(window, [](GLFWwindow* w, int key, int, int action, int) {
        if (action != GLFW_PRESS) return;
        auto* in = static_cast<InputState*>(glfwGetWindowUserPointer(w));
        if (key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(w, true);
        if (key == GLFW_KEY_P) in->paused = !in->paused;
        if (key == GLFW_KEY_TAB) {
            in->mouseCaptured = !in->mouseCaptured;
            in->firstMouse = true;
            glfwSetInputMode(w, GLFW_CURSOR,
                             in->mouseCaptured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        }
    });

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_MULTISAMPLE);

    try {
        Shader lit(asset("shaders/lit.vert"), asset("shaders/lit.frag"));

        auto sphere = Mesh::sphere();
        auto cube = Mesh::cube();

        // Покладіть свої картинки в assets/textures/: поки їх немає, будуть шахові заглушки
        Texture sunTex(asset("assets/textures/sun.jpg"), {1.0f, 0.85f, 0.3f}, {1.0f, 0.6f, 0.1f});
        Texture planetTex(asset("assets/textures/planet.jpg"), {0.2f, 0.45f, 0.9f}, {0.15f, 0.6f, 0.3f});
        Texture moonTex(asset("assets/textures/moon.jpg"), {0.75f, 0.75f, 0.75f}, {0.45f, 0.45f, 0.45f});
        Texture whiteTex(asset("assets/textures/__none__"), {1, 1, 1}, {1, 1, 1});

        float simTime = 0.0f;
        float lastFrame = static_cast<float>(glfwGetTime());

        while (!glfwWindowShouldClose(window)) {
            const float now = static_cast<float>(glfwGetTime());
            const float dt = now - lastFrame;
            lastFrame = now;
            if (!input.paused) simTime += dt;

            glfwPollEvents();
            processKeyboard(window, input.camera, dt);

            glClearColor(0.01f, 0.01f, 0.03f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            const float aspect = gHeight > 0 ? float(gWidth) / float(gHeight) : 1.0f;
            const glm::mat4 view = input.camera.view();
            const glm::mat4 proj = input.camera.projection(aspect);

            // ---------- Ієрархія трансформацій ----------
            // Сонце в центрі світу
            const glm::mat4 sunFrame(1.0f);

            // Планета: оберт по орбіті навколо сонця -> зсув на радіус орбіти
            const glm::mat4 planetOrbit =
                glm::rotate(sunFrame, simTime * 0.4f, glm::vec3(0, 1, 0)) *
                glm::translate(glm::mat4(1.0f), glm::vec3(7.0f, 0.0f, 0.0f));

            // Супутник: відносно системи координат планети
            const glm::mat4 moonOrbit =
                planetOrbit *
                glm::rotate(glm::mat4(1.0f), simTime * 1.5f, glm::vec3(0, 1, 0)) *
                glm::translate(glm::mat4(1.0f), glm::vec3(1.8f, 0.0f, 0.0f));

            // Друге джерело світла: блакитний «маяк» на нахиленій орбіті
            const glm::mat4 beaconFrame =
                glm::rotate(glm::mat4(1.0f), glm::radians(35.0f), glm::vec3(1, 0, 0)) *
                glm::rotate(glm::mat4(1.0f), -simTime * 0.7f, glm::vec3(0, 1, 0)) *
                glm::translate(glm::mat4(1.0f), glm::vec3(11.0f, 0.0f, 0.0f));

            // ---------- Освітлення (декілька джерел) ----------
            const std::vector<PointLight> lights = {
                {glm::vec3(sunFrame[3]),    {1.0f, 0.9f, 0.7f}, 2.2f, 0.02f, 0.002f},
                {glm::vec3(beaconFrame[3]), {0.3f, 0.6f, 1.0f}, 3.0f, 0.15f, 0.05f},
            };

            lit.use();
            lit.setMat4("uView", view);
            lit.setMat4("uProjection", proj);
            lit.setVec3("uViewPos", input.camera.position());
            lit.setInt("uTexture", 0);
            lit.setFloat("uAmbient", 0.04f);
            lit.setFloat("uShininess", 32.0f);
            uploadLights(lit, lights);

            // Сонце (світиться само)
            lit.setBool("uEmissive", true);
            lit.setVec3("uEmissiveColor", {1.0f, 1.0f, 1.0f});
            sunTex.bind(0);
            drawMesh(lit, *sphere,
                     glm::rotate(sunFrame, simTime * 0.1f, glm::vec3(0, 1, 0)) *
                         glm::scale(glm::mat4(1.0f), glm::vec3(2.0f)));

            // Маяк (світиться само)
            lit.setVec3("uEmissiveColor", lights[1].color * 1.5f);
            whiteTex.bind(0);
            drawMesh(lit, *cube,
                     beaconFrame * glm::rotate(glm::mat4(1.0f), simTime * 2.0f, glm::vec3(1, 1, 0)) *
                         glm::scale(glm::mat4(1.0f), glm::vec3(0.35f)));

            // Освітлені об'єкти
            lit.setBool("uEmissive", false);

            planetTex.bind(0);
            drawMesh(lit, *sphere,
                     planetOrbit *
                         glm::rotate(glm::mat4(1.0f), glm::radians(23.5f), glm::vec3(0, 0, 1)) *
                         glm::rotate(glm::mat4(1.0f), simTime * 2.0f, glm::vec3(0, 1, 0)) *
                         glm::scale(glm::mat4(1.0f), glm::vec3(0.8f)));

            moonTex.bind(0);
            drawMesh(lit, *sphere, moonOrbit * glm::scale(glm::mat4(1.0f), glm::vec3(0.25f)));

            glfwSwapBuffers(window);
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        glfwTerminate();
        return 1;
    }

    glfwTerminate();
    return 0;
}
